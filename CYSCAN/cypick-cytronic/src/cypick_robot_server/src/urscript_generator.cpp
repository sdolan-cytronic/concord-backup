#include "cypick_robot_server/urscript_generator.hpp"

#include <algorithm>
#include <charconv>
#include <iomanip>
#include <sstream>
#include <string>

namespace cypick_robot_server::urscript
{

// ---------------------------------------------------------------------------
// Helper: format a double the way Python str() / repr() does.
// Uses std::to_chars with no precision to obtain the shortest round-trip
// decimal representation, then ensures a decimal point is present (matching
// Python which always prints e.g. "2.0" rather than "2" for float values).
// ---------------------------------------------------------------------------
static std::string fmt_f(double v)
{
    char buf[32];
    auto [ptr, ec] = std::to_chars(buf, buf + sizeof(buf), v);
    std::string s(buf, ptr);

    // Ensure a decimal point exists so the value looks like a float literal,
    // matching Python's behaviour (e.g. 2.0 -> "2.0", not "2").
    if (s.find('.') == std::string::npos && s.find('e') == std::string::npos) {
        s += ".0";
    }
    return s;
}

// ---------------------------------------------------------------------------
// Function 1
// ---------------------------------------------------------------------------
std::string generate_original_complete_bin_to_tote_move_script(
    const Pose3& source, const Pose3& dest, const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    vac_pin    = config.vacuum_output;
    const int    suction_pin= config.suction_sensor_tool_pin;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;
    const double blend_small= config.blend_radius_small;
    const double vac_start_delay = config.vacuum_start_delay;

    const std::string sacc  = fmt_f(acc);
    const std::string svel  = fmt_f(vel);
    const std::string sbl   = fmt_f(blend_large);
    const std::string sbs   = fmt_f(blend_small);
    const std::string srx   = fmt_f(rx);
    const std::string sry   = fmt_f(ry);
    const std::string srz   = fmt_f(rz);
    const std::string svsd  = fmt_f(vac_start_delay);

    const Pose3& shbc  = config.safe_high_bin_center_pose;
    const Pose3& shop  = config.safe_high_outside_port_diagonal_to_tote_pose;

    const double floor_limit  = config.floor;
    const double max_depth    = source.z - config.max_penetration_depth;
    const double safe_depth   = std::max(max_depth, floor_limit);
    const double force_limit  = config.search_force_limit;
    const double approach_z   = source.z + config.approach_height;

    std::ostringstream ss;
    ss << std::fixed;

    // Header
    ss << "def complete_move_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 1)\n";

    // Current pose + textmsg
    ss << "    curr_pose = get_actual_tcp_pose()\n";
    ss << "    textmsg(\"Current 3:\", " << srx << ")\n";
    ss << "    textmsg(\"Current 4:\", " << sry << ")\n";
    ss << "    textmsg(\"Current 5:\", " << srz << ")\n";

    // Move to safe_high_outside_port (blend_large)
    ss << std::setprecision(3);
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to safe_high_bin_center (blend_small)
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbs << ")\n";

    // Initial approach
    ss << "    target_pose = p[" << source.x << ", "
       << "                    " << source.y << ", "
       << "                    " << approach_z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Turn on suction
    ss << "    set_digital_out(" << vac_pin << ", True)\n";
    ss << "    sleep(" << svsd << ")\n";

    // Suction search / descent
    if (config.suction_sensor_enabled) {
        ss << "    # Search for contact with suction feedback + force protection\n";
        ss << "    target_z = " << source.z << "\n";
        ss << "    floor_limit = " << safe_depth << "\n";
        ss << std::setprecision(4);
        ss << "    step_size = " << config.search_step_size << "\n";
        ss << std::setprecision(3);
        ss << "    search_vel = " << config.search_velocity << "\n";
        ss << std::setprecision(1);
        ss << "    force_limit = " << force_limit << "\n";
        ss << "    \n";
        ss << "    # Descend until suction achieved, force exceeded, or limit reached\n";
        ss << "    current_z = target_z\n";
        ss << "    suction_achieved = False\n";
        ss << "    while current_z > floor_limit and not suction_achieved:\n";
        ss << std::setprecision(3);
        ss << "        target_pose = p[" << source.x << ", "
           << "                        " << source.y << ", "
           << "                        current_z, "
           << "                        " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "        movel(target_pose, a=" << sacc << "/2, v=search_vel)\n";
        ss << "        \n";
        ss << "        # Check force limit\n";
        ss << "        if force() > force_limit:\n";
        ss << "            textmsg(\"Force limit reached\")\n";
        ss << "            break\n";
        ss << "        end\n";
        ss << "        # Check for good suction (Tool Digital Input " << suction_pin << ")\n";
        ss << "        if get_tool_digital_in(" << suction_pin << "):\n";
        ss << "            suction_achieved = True\n";
        ss << "        else:\n";
        ss << "            current_z = current_z - step_size\n";
        ss << "        end\n";
        ss << "    end\n";
        ss << "    \n";
    } else {
        // No suction sensor
        ss << std::setprecision(1);
        ss << "    # No suction sensor: move to pick point with force protection\n";
        ss << "    force_limit = " << force_limit << "\n";
        ss << std::setprecision(3);
        ss << "    target_z = " << source.z << "\n";
        ss << "    floor_limit = " << safe_depth << "\n";
        ss << std::setprecision(4);
        ss << "    step_size = " << config.search_step_size << "\n";
        ss << std::setprecision(3);
        ss << "    search_vel = " << config.search_velocity << "\n";
        ss << "    current_z = target_z\n";
        ss << "    while current_z > floor_limit:\n";
        ss << "        target_pose = p[" << source.x << ", "
           << "                        " << source.y << ", "
           << "                        current_z, "
           << "                        " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "        movel(target_pose, a=" << sacc << "/2, v=search_vel)\n";
        ss << "        if force() > force_limit:\n";
        ss << "            textmsg(\"Force limit reached\")\n";
        ss << "            break\n";
        ss << "        end\n";
        ss << "        current_z = current_z - step_size\n";
        ss << "    end\n";
    }

    // Grip delay
    ss << std::setprecision(3);
    ss << "    sleep(" << fmt_f(config.pick_suction_on_get_grip_delay_time) << ")\n";

    // Lift to safe_high_bin_center (blend_large)
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Lift to safe_high_outside_port (blend_large)
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Signal out of bin
    ss << "    # Signal robot safely out of bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Move to destination
    ss << "    target_pose = p[" << dest.x << ", "
       << "                    " << dest.y << ", "
       << "                    " << dest.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Turn off suction
    ss << "    set_digital_out(" << vac_pin << ", False)\n";

    // Drop delay
    ss << "    sleep(" << fmt_f(config.drop_suction_off_delay_time) << ")\n";

    // Return to safe_high_outside_port
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "complete_move_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 2
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_home_to_bin_pick_script(
    const Pose3& source, const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    vac_pin    = config.vacuum_output;
    const int    suction_pin= config.suction_sensor_tool_pin;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_small= config.blend_radius_small;
    const double vac_start_delay = config.vacuum_start_delay;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbs  = fmt_f(blend_small);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);
    const std::string svsd = fmt_f(vac_start_delay);

    const Pose3& shbc = config.safe_high_bin_center_pose;

    const double floor_limit = config.floor;
    const double max_depth   = source.z - config.max_penetration_depth;
    const double safe_depth  = std::max(max_depth, floor_limit);
    const double approach_z  = source.z + config.approach_height;

    std::ostringstream ss;
    ss << std::fixed;

    ss << "def home_to_bin_pick_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 1)\n";

    // Move to safe_high_bin_center (blend_small)
    ss << std::setprecision(3);
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbs << ")\n";

    // Initial approach
    ss << "    target_pose = p[" << source.x << ", "
       << "                    " << source.y << ", "
       << "                    " << approach_z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Turn on suction
    ss << "    set_digital_out(" << vac_pin << ", True)\n";
    ss << "    sleep(" << svsd << ")\n";

    // Suction search / descent
    if (config.suction_sensor_enabled) {
        ss << "    # Search for contact with suction feedback\n";
        ss << "    target_z = " << source.z << "\n";
        ss << "    floor_limit = " << safe_depth << "\n";
        ss << std::setprecision(4);
        ss << "    step_size = " << config.search_step_size << "\n";
        ss << std::setprecision(3);
        ss << "    search_vel = " << config.search_velocity << "\n";
        ss << "    \n";
        ss << "    # Descend until suction achieved or limit reached\n";
        ss << "    current_z = target_z\n";
        ss << "    suction_achieved = False\n";
        ss << "    while current_z > floor_limit and not suction_achieved:\n";
        ss << "        target_pose = p[" << source.x << ", "
           << "                        " << source.y << ", "
           << "                        current_z, "
           << "                        " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "        movel(target_pose, a=" << sacc << "/2, v=search_vel)\n";
        ss << "        \n";
        ss << "        # Check for good suction (Tool Digital Input " << suction_pin << ")\n";
        ss << "        if get_tool_digital_in(" << suction_pin << "):\n";
        ss << "            suction_achieved = True\n";
        ss << "        else:\n";
        ss << "            current_z = current_z - step_size\n";
        ss << "        end\n";
        ss << "    end\n";
        ss << "    \n";
    } else {
        // No suction sensor: move directly to pick point
        ss << std::setprecision(3);
        ss << "    # No suction sensor: move directly to pick point\n";
        ss << "    target_pose = p[" << source.x << ", "
           << "                    " << source.y << ", "
           << "                    " << source.z << ", "
           << "                    " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "    movel(target_pose, a=" << sacc << "/2, v=" << config.search_velocity << ")\n";
    }

    // Grip delay
    ss << std::setprecision(3);
    ss << "    sleep(" << fmt_f(config.pick_suction_on_get_grip_delay_time) << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "home_to_bin_pick_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 3
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_bin_thru_home_to_tote_script(
    const Pose3& dest, const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbl  = fmt_f(blend_large);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);

    const Pose3& shbc = config.safe_high_bin_center_pose;
    const Pose3& shop = config.safe_high_outside_port_diagonal_to_tote_pose;
    const Pose3& home = config.home_pose;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(3);

    ss << "def bin_thru_home_to_tote_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 1)\n";

    // Lift to bin center
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to home position
    ss << "    target_pose = p[" << home.x << ", "
       << "                    " << home.y << ", "
       << "                    " << home.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Signal out of bin
    ss << "    # Signal robot safely out of bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Move to outside port
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to destination
    ss << "    target_pose = p[" << dest.x << ", "
       << "                    " << dest.y << ", "
       << "                    " << dest.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "bin_thru_home_to_tote_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 4
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_bin_to_home_position_script(
    const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbl  = fmt_f(blend_large);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);

    const Pose3& shbc = config.safe_high_bin_center_pose;
    const Pose3& home = config.home_pose;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(3);

    ss << "def bin_to_home_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 1)\n";

    // Lift to bin center
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to home
    ss << "    target_pose = p[" << home.x << ", "
       << "                    " << home.y << ", "
       << "                    " << home.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Signal out of bin
    ss << "    # Signal robot safely out of bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "bin_to_home_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 5
// ---------------------------------------------------------------------------
std::string generate_robot_arm_drop_item_script(const RobotConfig& config)
{
    const int    vac_pin    = config.vacuum_output;
    const int    drop_pin   = config.drop_detector_input;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    result_reg = config.drop_verified_rtde_register;
    const double timeout    = config.drop_verify_timeout_sec;

    // Beam-break verification:
    //   - Drop detector pin sits HIGH when the beam is unbroken (sensor alive).
    //   - Item passing through the beam pulses the line LOW briefly.
    //   - We watch for HIGH -> LOW -> HIGH within `timeout` after vacuum off.
    //   - URScript polls via sync() (UR e-Series servo cycle = 2ms) so it can
    //     catch fast pulses Python-side polling would miss.
    //   - moving_reg flag mimics motion so robot_server's send_motion_script
    //     waits for completion. result_reg is the verdict for the C++ side.
    std::ostringstream ss;
    ss << "def drop_item_script():\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    write_output_integer_register(" << result_reg << ", 0)\n";
    ss << "    set_digital_out(" << vac_pin << ", False)\n";
    ss << "    sleep(" << fmt_f(config.drop_suction_off_delay_time) << ")\n";
    ss << "    saw_break = False\n";
    ss << "    elapsed = 0.0\n";
    ss << "    deadline = " << fmt_f(timeout) << "\n";
    ss << "    while elapsed < deadline:\n";
    ss << "        beam = get_digital_in(" << drop_pin << ")\n";
    ss << "        if not beam:\n";
    ss << "            saw_break = True\n";
    ss << "        elif saw_break:\n";
    ss << "            write_output_integer_register(" << result_reg << ", 1)\n";
    // `break` (not `return`) — bare `return` from a URScript def is a parse
    // error on this controller's firmware, which rejects the whole script.
    ss << "            break\n";
    ss << "        end\n";
    ss << "        sync()\n";
    ss << "        elapsed = elapsed + (1.0 / 500.0)\n";
    ss << "    end\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";
    ss << "end\n";
    ss << "drop_item_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 6
// ---------------------------------------------------------------------------
std::string generate_robot_arm_drop_item_into_autobagger_script(const RobotConfig& config)
{
    const int    vac_pin    = config.vacuum_output;
    const int    bag_cycle  = config.autobag_cycle_output;
    const int    bag_ready  = config.autobag_ready_input;
    const int    bag_error  = config.autobag_error_input;
    const double pulse_dur  = config.autobag_cycle_pulse_duration;
    const double poll_sleep = config.autobag_poll_sleep;

    std::ostringstream ss;
    ss << "def drop_item_script():\n";
    ss << "    set_digital_out(" << vac_pin << ", False)\n";
    ss << "    sleep(" << fmt_f(config.drop_suction_off_delay_time) << ")\n";
    ss << "    \n";
    ss << "    # --- Autobagger cycle ---\n";
    ss << "    # Wait for bagger ready (I" << bag_ready << ") and no error (I" << bag_error << ")\n";
    ss << "    while not get_digital_in(" << bag_ready << ") or get_digital_in(" << bag_error << "):\n";
    ss << "        sleep(" << fmt_f(poll_sleep) << ")\n";
    ss << "    end\n";
    ss << "    # Activate D" << bag_cycle << " to cycle the bagger\n";
    ss << "    set_digital_out(" << bag_cycle << ", True)\n";
    ss << "    sleep(" << fmt_f(pulse_dur) << ")\n";
    ss << "    set_digital_out(" << bag_cycle << ", False)\n";
    ss << "end\n";
    ss << "drop_item_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 7
// ---------------------------------------------------------------------------
std::string generate_robot_arm_cycle_autobagger_script(const RobotConfig& config)
{
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    bag_cycle  = config.autobag_cycle_output;
    const int    bag_ready  = config.autobag_ready_input;
    const int    bag_error  = config.autobag_error_input;
    const double pulse_dur  = config.autobag_cycle_pulse_duration;
    const double poll_sleep = config.autobag_poll_sleep;

    std::ostringstream ss;
    ss << "def cycle_autobagger_script():\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Wait for bagger ready (I" << bag_ready << ") and no error (I" << bag_error << ")\n";
    ss << "    while not get_digital_in(" << bag_ready << ") or get_digital_in(" << bag_error << "):\n";
    ss << "        sleep(" << fmt_f(poll_sleep) << ")\n";
    ss << "    end\n";
    ss << "    # Activate D" << bag_cycle << " to cycle the bagger\n";
    ss << "    set_digital_out(" << bag_cycle << ", True)\n";
    ss << "    sleep(" << fmt_f(pulse_dur) << ")\n";
    ss << "    set_digital_out(" << bag_cycle << ", False)\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";
    ss << "end\n";
    ss << "cycle_autobagger_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 8
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_tote_to_home_position_script(
    const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbl  = fmt_f(blend_large);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);

    const Pose3& home = config.home_pose;
    const Pose3& shop = config.safe_high_outside_port_diagonal_to_tote_pose;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(3);

    ss << "def tote_to_home_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Lift to safe diagonal first so the return doesn't cross the bin or
    // skim the tote rim — symmetric with bin_thru_home_to_tote_script.
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Return to home
    ss << "    target_pose = p[" << home.x << ", "
       << "                    " << home.y << ", "
       << "                    " << home.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "tote_to_home_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 9
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_tote_thru_home_to_repick_from_bin_script(
    const Pose3& source, const RobotConfig& config)
{
    const double acc         = config.max_acc;
    const double vel         = config.max_vel;
    const double rx          = config.default_orientation.rx;
    const double ry          = config.default_orientation.ry;
    const double rz          = config.default_orientation.rz;
    const int    vac_pin     = config.vacuum_output;
    const int    suction_pin = config.suction_sensor_tool_pin;
    const int    moving_reg  = config.robot_moving_rtde_register;
    const int    in_bin_reg  = config.robot_in_or_over_bin_rtde_register;
    const double blend_large = config.blend_radius_large;
    const double blend_medium= config.blend_radius_medium;
    const double vac_start_delay = config.vacuum_start_delay;

    const std::string sacc  = fmt_f(acc);
    const std::string svel  = fmt_f(vel);
    const std::string sbl   = fmt_f(blend_large);
    const std::string sbm   = fmt_f(blend_medium);
    const std::string srx   = fmt_f(rx);
    const std::string sry   = fmt_f(ry);
    const std::string srz   = fmt_f(rz);
    const std::string svsd  = fmt_f(vac_start_delay);

    const Pose3& shop = config.safe_high_outside_port_diagonal_to_tote_pose;
    const Pose3& home = config.home_pose;
    const Pose3& shbc = config.safe_high_bin_center_pose;

    const double floor_limit = config.floor;
    const double max_depth   = source.z - config.max_penetration_depth;
    const double safe_depth  = std::max(max_depth, floor_limit);
    const double approach_z  = source.z + config.approach_height;

    std::ostringstream ss;
    ss << std::fixed;

    ss << "def tote_move_to_bin_to_repick_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Move to outside port
    ss << std::setprecision(3);
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to home
    ss << "    target_pose = p[" << home.x << ", "
       << "                    " << home.y << ", "
       << "                    " << home.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Signal entering bin
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 1)\n";

    // Move to bin center
    ss << "    target_pose = p[" << shbc.x << ", "
       << "                    " << shbc.y << ", "
       << "                    " << shbc.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbm << ")\n";

    // Initial approach
    ss << "    target_pose = p[" << source.x << ", "
       << "                    " << source.y << ", "
       << "                    " << approach_z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Turn on suction
    ss << "    set_digital_out(" << vac_pin << ", True)\n";
    ss << "    sleep(" << svsd << ")\n";

    // Suction search / descent
    if (config.suction_sensor_enabled) {
        ss << "    # Search for contact with suction feedback\n";
        ss << "    target_z = " << source.z << "\n";
        ss << "    floor_limit = " << safe_depth << "\n";
        ss << std::setprecision(4);
        ss << "    step_size = " << config.search_step_size << "\n";
        ss << std::setprecision(3);
        ss << "    search_vel = " << config.search_velocity << "\n";
        ss << "    \n";
        ss << "    # Descend until suction achieved or limit reached\n";
        ss << "    current_z = target_z\n";
        ss << "    suction_achieved = False\n";
        ss << "    while current_z > floor_limit and not suction_achieved:\n";
        ss << "        target_pose = p[" << source.x << ", "
           << "                        " << source.y << ", "
           << "                        current_z, "
           << "                        " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "        movel(target_pose, a=" << sacc << "/2, v=search_vel)\n";
        ss << "        \n";
        ss << "        # Check for good suction (Tool Digital Input " << suction_pin << ")\n";
        ss << "        if get_tool_digital_in(" << suction_pin << "):\n";
        ss << "            suction_achieved = True\n";
        ss << "        else:\n";
        ss << "            current_z = current_z - step_size\n";
        ss << "        end\n";
        ss << "    end\n";
        ss << "    \n";
    } else {
        // No suction sensor
        ss << std::setprecision(3);
        ss << "    # No suction sensor: move directly to pick point\n";
        ss << "    target_pose = p[" << source.x << ", "
           << "                    " << source.y << ", "
           << "                    " << source.z << ", "
           << "                    " << srx << ", " << sry << ", " << srz << "]\n";
        ss << "    movel(target_pose, a=" << sacc << "/2, v=" << config.search_velocity << ")\n";
    }

    // Grip delay
    ss << std::setprecision(3);
    ss << "    sleep(" << fmt_f(config.pick_suction_on_get_grip_delay_time) << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "tote_move_to_bin_to_repick_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 10
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_from_home_to_tote_script(
    const Pose3& dest, const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbl  = fmt_f(blend_large);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);

    const Pose3& shop = config.safe_high_outside_port_diagonal_to_tote_pose;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(3);

    ss << "def home_to_tote_script():\n";
    ss << "    # Signal robot moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    # Signal robot in bin via integer register\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Pass through safe diagonal so the path stays clear of the bin/tote
    // rim — symmetric with bin_thru_home_to_tote_script and tote_to_home.
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Move to destination tote point
    ss << "    target_pose = p[" << dest.x << ", "
       << "                    " << dest.y << ", "
       << "                    " << dest.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    // Signal stopped moving
    ss << "    # Signal robot stopped moving via integer register\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";

    ss << "end\n";
    ss << "home_to_tote_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 10b — Indicate drop pose (visual cue after suction loss in transit)
// ---------------------------------------------------------------------------
std::string generate_robot_arm_move_to_indicate_drop_pose_script(
    const Pose3& target, const RobotConfig& config)
{
    const double acc        = config.max_acc;
    const double vel        = config.max_vel;
    const double rx         = config.default_orientation.rx;
    const double ry         = config.default_orientation.ry;
    const double rz         = config.default_orientation.rz;
    const int    moving_reg = config.robot_moving_rtde_register;
    const int    in_bin_reg = config.robot_in_or_over_bin_rtde_register;
    const double blend_large= config.blend_radius_large;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string sbl  = fmt_f(blend_large);
    const std::string srx  = fmt_f(rx);
    const std::string sry  = fmt_f(ry);
    const std::string srz  = fmt_f(rz);

    const Pose3& shop = config.safe_high_outside_port_diagonal_to_tote_pose;

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(3);

    ss << "def indicate_drop_pose_script():\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    write_output_integer_register(" << in_bin_reg << ", 0)\n";

    // Pass through safe diagonal so we don't swipe a tote/bin rim on the
    // way back to the captured pose, which can be anywhere mid-workspace.
    ss << "    target_pose = p[" << shop.x << ", "
       << "                    " << shop.y << ", "
       << "                    " << shop.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ", r=" << sbl << ")\n";

    // Final movel to the captured drop xyz, gripper-down orientation.
    ss << "    target_pose = p[" << target.x << ", "
       << "                    " << target.y << ", "
       << "                    " << target.z << ", "
       << "                    " << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";

    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";
    ss << "end\n";
    ss << "indicate_drop_pose_script()\n";

    return ss.str();
}

// ---------------------------------------------------------------------------
// Function 11
// ---------------------------------------------------------------------------
std::string generate_robot_jog_relative_script(
    const Pose6& target, const RobotConfig& config)
{
    const double acc        = config.jog_acc;
    const double vel        = config.jog_vel;
    const int    moving_reg = config.robot_moving_rtde_register;

    const std::string sacc = fmt_f(acc);
    const std::string svel = fmt_f(vel);
    const std::string srx  = fmt_f(target.rx);
    const std::string sry  = fmt_f(target.ry);
    const std::string srz  = fmt_f(target.rz);

    std::ostringstream ss;
    ss << std::fixed << std::setprecision(4);

    ss << "def jog_relative_script():\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
    ss << "    target_pose = p[" << target.x << ", "
       << target.y << ", "
       << target.z << ", "
       << srx << ", " << sry << ", " << srz << "]\n";
    ss << "    movel(target_pose, a=" << sacc << ", v=" << svel << ")\n";
    ss << "    write_output_integer_register(" << moving_reg << ", 0)\n";
    ss << "end\n";
    ss << "jog_relative_script()\n";

    return ss.str();
}

}  // namespace cypick_robot_server::urscript
