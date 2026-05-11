#pragma once

#include <string>

namespace cypick_robot_server::urscript
{

struct Pose3 { double x, y, z; };
struct Orientation { double rx, ry, rz; };
struct Pose6 { double x, y, z, rx, ry, rz; };

struct RobotConfig {
    // network
    std::string robot_ip = "192.168.203.105";
    int urscript_port = 30002;

    // robot_motion
    double max_acc = 0.9, max_vel = 1.5;
    double approach_height = 0.03;
    double pick_suction_on_get_grip_delay_time = 0.2;
    double drop_suction_off_delay_time = 0.1;
    double drop_height = 0.05;
    double sleep_time = 0.2;
    double end_effector_width = 0.05;
    double socket_timeout = 2.0;
    double reconnect_wait_timeout = 5.0;
    double connection_check_rate_hz = 1.0;
    bool suction_sensor_enabled = true;

    // workspace
    double x_min_limit = -0.45, x_max_limit = 0.25;
    double y_min_limit = 0.45, y_max_limit = 0.9;
    double ceiling = 0.32, floor = -0.0427;
    double tote_x_min_limit = -0.268, tote_x_max_limit = 0.266;
    double tote_y_min_limit = -0.73, tote_y_max_limit = 0.1;
    double tote_z_max_limit = 1.9, tote_z_min_limit = -0.266;

    // waypoints
    Pose3 home_pose{0.228, 0.424, 0.439};
    Pose3 safe_high_bin_center_pose{0.017, 0.494, 0.489};
    Pose3 safe_high_outside_port_diagonal_to_tote_pose{0.345, 0.344, 0.238};
    Pose3 destination_tote_pose{0.391, -0.226, 0.158};
    Orientation default_orientation{-3.14159, -0.265, 0.0};

    // search
    double max_penetration_depth = 0.03;
    double search_step_size = 0.005;
    double search_velocity = 0.03;
    double search_force_limit = 20.0;

    // size_gate
    std::string size_gate_units = "mm";
    double size_gate_tolerance_pct = 12.5;

    // io_pins
    int vacuum_output = 4;
    int autobag_cycle_output = 0;
    int autobag_ready_input = 0;
    int autobag_error_input = 1;
    int suction_sensor_tool_pin = 1;
    int drop_detector_input = 7;
    int robot_moving_rtde_register = 12;
    int robot_in_or_over_bin_rtde_register = 13;
    int drop_verified_rtde_register = 14;   // URScript writes 1 if beam-break verified, 0 if timeout

    // drop verification
    double drop_verify_timeout_sec = 2.0;

    // urscript_gen
    double jog_acc = 0.5, jog_vel = 0.25;
    double blend_radius_large = 0.2;
    double blend_radius_medium = 0.15;
    double blend_radius_small = 0.1;
    double vacuum_start_delay = 0.1;
    double autobag_cycle_pulse_duration = 2.0;
    double autobag_poll_sleep = 0.1;
};

std::string generate_original_complete_bin_to_tote_move_script(
    const Pose3& source, const Pose3& dest, const RobotConfig& config);

std::string generate_robot_arm_move_from_home_to_bin_pick_script(
    const Pose3& source, const RobotConfig& config);

std::string generate_robot_arm_move_from_bin_thru_home_to_tote_script(
    const Pose3& dest, const RobotConfig& config);

std::string generate_robot_arm_move_from_bin_to_home_position_script(
    const RobotConfig& config);

std::string generate_robot_arm_drop_item_script(
    const RobotConfig& config);

std::string generate_robot_arm_drop_item_into_autobagger_script(
    const RobotConfig& config);

std::string generate_robot_arm_cycle_autobagger_script(
    const RobotConfig& config);

std::string generate_robot_arm_move_from_tote_to_home_position_script(
    const RobotConfig& config);

std::string generate_robot_arm_move_from_tote_thru_home_to_repick_from_bin_script(
    const Pose3& source, const RobotConfig& config);

std::string generate_robot_arm_move_from_home_to_tote_script(
    const Pose3& dest, const RobotConfig& config);

// Drive to an arbitrary captured pose for visual indication (drop location).
// Routes through safe_high_outside_port_diagonal_to_tote_pose so the path
// clears the bin/tote rims regardless of starting pose. Uses default
// orientation (gripper-down) at the target — the operator looks for the
// arm pointing at the workspace; the orientation at the moment of grip
// loss isn't preserved.
std::string generate_robot_arm_move_to_indicate_drop_pose_script(
    const Pose3& target, const RobotConfig& config);

std::string generate_robot_jog_relative_script(
    const Pose6& target, const RobotConfig& config);

}  // namespace cypick_robot_server::urscript
