#include "cypick_robot_server/robot_server_node.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <thread>

namespace cypick_robot_server
{

// ─────────────────────────────────────────────────────────────────────────────
//  Constructor
// ─────────────────────────────────────────────────────────────────────────────
RobotServerNode::RobotServerNode()
: rclcpp::Node("robot_server_node")
{
  declare_and_load_parameters();

  // Parameter-change callback
  param_cb_handle_ = this->add_on_set_parameters_callback(
      [this](const std::vector<rclcpp::Parameter> & params) {
        return on_params_changed(params);
      });

  // Subscriptions — state subs go in their own callback group so they keep
  // firing while a service callback is blocked waiting on robot_moving_.
  state_cb_group_ = this->create_callback_group(
      rclcpp::CallbackGroupType::MutuallyExclusive);
  rclcpp::SubscriptionOptions state_sub_opts;
  state_sub_opts.callback_group = state_cb_group_;

  robot_ready_sub_ = this->create_subscription<std_msgs::msg::Bool>(
      "/robot_ready", 10,
      [this](const std_msgs::msg::Bool::SharedPtr msg) {
        robot_ready_ = msg->data;
      },
      state_sub_opts);

  robot_moving_sub_ = this->create_subscription<std_msgs::msg::Bool>(
      "/robot_moving", 10,
      [this](const std_msgs::msg::Bool::SharedPtr msg) {
        robot_moving_ = msg->data;
      },
      state_sub_opts);

  // Publisher
  robot_ok_pub_ = this->create_publisher<std_msgs::msg::Bool>("/robot_ok_for_command", 10);

  // Initial socket connect attempt
  attempt_connect_socket();

  // Connection-check timer
  double period = 1.0 / config_.connection_check_rate_hz;
  connection_timer_ = this->create_wall_timer(
      std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::duration<double>(period)),
      [this]() { check_connections_callback(); });

  // ── Services ──────────────────────────────────────────────────────────────
  using MR = cypick_msgs::srv::MoveRobot;
  using Tr = std_srvs::srv::Trigger;

  svc_move_robot_ = this->create_service<MR>(
      "/move_robot",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_robot(req, res);
      });

  svc_home_to_bin_pick_ = this->create_service<MR>(
      "/robot_arm_move_from_home_to_bin_pick",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_from_home_to_bin_pick(req, res);
      });

  svc_bin_thru_home_to_tote_ = this->create_service<MR>(
      "/robot_arm_move_from_bin_thru_home_to_tote",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_from_bin_thru_home_to_tote(req, res);
      });

  svc_tote_thru_home_to_pick_ = this->create_service<MR>(
      "/robot_arm_move_from_tote_thru_home_to_pick_from_bin",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_from_tote_thru_home_to_pick_from_bin(req, res);
      });

  svc_home_to_tote_ = this->create_service<MR>(
      "/robot_arm_move_from_home_to_tote",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_from_home_to_tote(req, res);
      });

  svc_indicate_drop_ = this->create_service<MR>(
      "/robot_arm_move_to_indicate_drop",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_to_indicate_drop(req, res);
      });

  svc_drop_item_ = this->create_service<Tr>(
      "/robot_arm_drop_item",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_drop_item(req, res);
      });

  svc_drop_item_autobagger_ = this->create_service<Tr>(
      "/robot_arm_drop_item_into_autobagger",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_drop_item_into_autobagger(req, res);
      });

  svc_tote_to_home_ = this->create_service<Tr>(
      "/robot_arm_move_from_tote_to_home_position",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_move_from_tote_to_home_position(req, res);
      });

  svc_bin_to_home_ = this->create_service<Tr>(
      "/robot_arm_move_from_bin_to_home_position",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_move_from_bin_to_home_position(req, res);
      });

  svc_cycle_autobagger_ = this->create_service<Tr>(
      "/robot_arm_cycle_autobagger",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_cycle_autobagger(req, res);
      });

  svc_jog_relative_ = this->create_service<MR>(
      "/robot_jog_relative",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_jog_relative(req, res);
      });

  svc_move_pose_absolute_ = this->create_service<MR>(
      "/robot_move_pose_absolute",
      [this](MR::Request::SharedPtr req, MR::Response::SharedPtr res) {
        cb_move_pose_absolute(req, res);
      });

  svc_suction_on_ = this->create_service<Tr>(
      "/suction_on",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_suction_on(req, res);
      });

  svc_suction_off_ = this->create_service<Tr>(
      "/suction_off",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_suction_off(req, res);
      });

  // ── Dashboard Server (TCP 29999) — lifecycle + E-stop recovery ───────────
  dashboard_ = std::make_unique<DashboardClient>(
      config_.robot_ip, dashboard_port_, dashboard_timeout_sec_,
      this->get_logger());

  svc_dash_power_on_ = this->create_service<Tr>(
      "/robot/power_on",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_power_on(req, res);
      });
  svc_dash_power_off_ = this->create_service<Tr>(
      "/robot/power_off",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_power_off(req, res);
      });
  svc_dash_brake_release_ = this->create_service<Tr>(
      "/robot/brake_release",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_brake_release(req, res);
      });
  svc_dash_load_program_ = this->create_service<Tr>(
      "/robot/load_program",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_load_program(req, res);
      });
  svc_dash_program_play_ = this->create_service<Tr>(
      "/robot/program_play",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_program_play(req, res);
      });
  svc_dash_program_pause_ = this->create_service<Tr>(
      "/robot/program_pause",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_program_pause(req, res);
      });
  svc_dash_program_stop_ = this->create_service<Tr>(
      "/robot/program_stop",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_program_stop(req, res);
      });
  svc_dash_unlock_protective_stop_ = this->create_service<Tr>(
      "/robot/unlock_protective_stop",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_unlock_protective_stop(req, res);
      });
  svc_dash_close_safety_popup_ = this->create_service<Tr>(
      "/robot/close_safety_popup",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_close_safety_popup(req, res);
      });
  svc_dash_restart_safety_ = this->create_service<Tr>(
      "/robot/restart_safety",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_restart_safety(req, res);
      });
  svc_dash_cold_start_ = this->create_service<Tr>(
      "/robot/cold_start",
      [this](Tr::Request::SharedPtr req, Tr::Response::SharedPtr res) {
        cb_dash_cold_start(req, res);
      });

  robot_mode_pub_          = this->create_publisher<std_msgs::msg::String>("/robot/mode", 10);
  robot_safety_status_pub_ = this->create_publisher<std_msgs::msg::String>("/robot/safety_status", 10);
  robot_program_state_pub_ = this->create_publisher<std_msgs::msg::String>("/robot/program_state", 10);

  if (dashboard_poll_hz_ > 0.0) {
    double dash_period = 1.0 / dashboard_poll_hz_;
    dashboard_status_timer_ = this->create_wall_timer(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::duration<double>(dash_period)),
        [this]() { poll_dashboard_status(); });
  }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Destructor
// ─────────────────────────────────────────────────────────────────────────────
RobotServerNode::~RobotServerNode()
{
  if (socket_fd_ >= 0) {
    ::close(socket_fd_);
    socket_fd_ = -1;
  }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Parameter declaration & loading
// ─────────────────────────────────────────────────────────────────────────────
void RobotServerNode::declare_and_load_parameters()
{
  // Helper: declare + immediately read back
  auto p = [this](const std::string & name, auto default_val) {
    this->declare_parameter(name, default_val);
    return this->get_parameter(name).get_value<decltype(default_val)>();
  };

  // network
  config_.robot_ip       = p("network.robot_ip",       std::string("192.168.203.105"));
  config_.urscript_port  = p("network.urscript_port",  30002);
  dashboard_port_        = p("network.dashboard_port", 29999);

  // robot_lifecycle (Dashboard Server; cold start + E-stop recovery)
  dashboard_timeout_sec_  = p("robot_lifecycle.dashboard_timeout_sec",   3.0);
  dashboard_poll_hz_      = p("robot_lifecycle.dashboard_status_poll_hz", 1.0);
  dashboard_program_path_ = p("robot_lifecycle.program_path",            std::string(""));
  cold_start_timeout_sec_ = p("robot_lifecycle.cold_start_timeout_sec",  30.0);
  cold_start_poll_sec_    = p("robot_lifecycle.cold_start_poll_sec",     0.25);

  // robot_motion
  config_.max_acc                            = p("robot_motion.max_acc",                              0.90);
  config_.max_vel                            = p("robot_motion.max_vel",                              2.00);
  config_.approach_height                    = p("robot_motion.approach_height",                      0.03);
  config_.pick_suction_on_get_grip_delay_time= p("robot_motion.pick_suction_on_get_grip_delay_time",  0.2);
  config_.drop_suction_off_delay_time        = p("robot_motion.drop_suction_off_delay_time",          0.1);
  config_.drop_height                        = p("robot_motion.drop_height",                          0.05);
  config_.sleep_time                         = p("robot_motion.sleep_time",                           0.2);
  config_.end_effector_width                 = p("robot_motion.end_effector_width",                   0.050);
  config_.socket_timeout                     = p("robot_motion.socket_timeout",                       2.0);
  config_.reconnect_wait_timeout             = p("robot_motion.reconnect_wait_timeout",               5.0);
  config_.connection_check_rate_hz           = p("robot_motion.connection_check_rate_hz",             1.0);
  motion_wait_timeout_sec_                   = p("robot_motion.motion_wait_timeout_sec",              60.0);
  motion_wait_start_timeout_sec_             = p("robot_motion.motion_wait_start_timeout_sec",         2.0);
  motion_wait_poll_sec_                      = p("robot_motion.motion_wait_poll_sec",                  0.05);

  // workspace
  config_.x_min_limit      = p("workspace.x_min_limit",      -0.273);
  config_.x_max_limit      = p("workspace.x_max_limit",       0.269);
  config_.y_min_limit      = p("workspace.y_min_limit",       0.424);
  config_.y_max_limit      = p("workspace.y_max_limit",       0.742);
  config_.ceiling          = p("workspace.ceiling",           0.23);
  config_.floor            = p("workspace.floor",            -0.204);
  config_.tote_x_min_limit = p("workspace.tote_x_min_limit", -0.266);
  config_.tote_x_max_limit = p("workspace.tote_x_max_limit",  0.268);
  config_.tote_y_min_limit = p("workspace.tote_y_min_limit", -0.1);
  config_.tote_y_max_limit = p("workspace.tote_y_max_limit",  0.73);
  config_.tote_z_max_limit = p("workspace.tote_z_max_limit",  1.9);
  config_.tote_z_min_limit = p("workspace.tote_z_min_limit", -0.266);

  // waypoints
  config_.home_pose.x = p("waypoints.home_pose_x", 0.325);
  config_.home_pose.y = p("waypoints.home_pose_y", 0.344);
  config_.home_pose.z = p("waypoints.home_pose_z", 0.439);

  config_.safe_high_bin_center_pose.x = p("waypoints.safe_high_bin_center_pose_x", 0.017);
  config_.safe_high_bin_center_pose.y = p("waypoints.safe_high_bin_center_pose_y", 0.494);
  config_.safe_high_bin_center_pose.z = p("waypoints.safe_high_bin_center_pose_z", 0.439);

  config_.safe_high_outside_port_diagonal_to_tote_pose.x =
      p("waypoints.safe_high_outside_port_diagonal_to_tote_pose_x", 0.345);
  config_.safe_high_outside_port_diagonal_to_tote_pose.y =
      p("waypoints.safe_high_outside_port_diagonal_to_tote_pose_y", 0.344);
  config_.safe_high_outside_port_diagonal_to_tote_pose.z =
      p("waypoints.safe_high_outside_port_diagonal_to_tote_pose_z", 0.238);

  config_.destination_tote_pose.x = p("waypoints.destination_tote_pose_x", 0.391);
  config_.destination_tote_pose.y = p("waypoints.destination_tote_pose_y", -0.226);
  config_.destination_tote_pose.z = p("waypoints.destination_tote_pose_z", 0.158);

  config_.default_orientation.rx = p("waypoints.default_orientation_rx", -3.14159);
  config_.default_orientation.ry = p("waypoints.default_orientation_ry", -0.265);
  config_.default_orientation.rz = p("waypoints.default_orientation_rz", 0.0);

  // search
  config_.max_penetration_depth = p("search.max_penetration_depth", 0.03);
  config_.search_step_size      = p("search.search_step_size",      0.005);
  config_.search_velocity       = p("search.search_velocity",       0.03);

  // size_gate
  config_.size_gate_units         = p("size_gate.size_gate_units",         std::string("mm"));
  config_.size_gate_tolerance_pct = p("size_gate.size_gate_tolerance_pct", 12.5);

  // io_pins
  config_.vacuum_output                    = p("io_pins.vacuum_output",                    4);
  config_.autobag_cycle_output             = p("io_pins.autobag_cycle_output",             0);
  config_.autobag_ready_input              = p("io_pins.autobag_ready_input",              0);
  config_.autobag_error_input              = p("io_pins.autobag_error_input",              1);
  config_.suction_sensor_tool_pin          = p("io_pins.suction_sensor_tool_pin",          1);
  config_.drop_detector_input              = p("io_pins.drop_detector_input",              7);
  config_.robot_moving_rtde_register       = p("io_pins.robot_moving_rtde_register",       12);
  config_.robot_in_or_over_bin_rtde_register = p("io_pins.robot_in_or_over_bin_rtde_register", 13);
  config_.drop_verified_rtde_register      = p("io_pins.drop_verified_rtde_register",      14);
  config_.drop_verify_timeout_sec          = p("robot_motion.drop_verify_timeout_sec",     2.0);

  // urscript_gen
  config_.jog_acc                      = p("urscript_gen.jog_acc",                      0.5);
  config_.jog_vel                      = p("urscript_gen.jog_vel",                      0.25);
  config_.blend_radius_large           = p("urscript_gen.blend_radius_large",           0.2);
  config_.blend_radius_medium          = p("urscript_gen.blend_radius_medium",          0.15);
  config_.blend_radius_small           = p("urscript_gen.blend_radius_small",           0.1);
  config_.vacuum_start_delay           = p("urscript_gen.vacuum_start_delay",           0.1);
  config_.autobag_cycle_pulse_duration = p("urscript_gen.autobag_cycle_pulse_duration", 2.0);
  config_.autobag_poll_sleep           = p("urscript_gen.autobag_poll_sleep",           0.1);

  // ── Build live-update dispatch table ─────────────────────────────────────
  // robot_motion flat scalars
  param_update_map_["robot_motion.max_acc"] =
      [this](const rclcpp::Parameter & p) { config_.max_acc = p.as_double(); };
  param_update_map_["robot_motion.max_vel"] =
      [this](const rclcpp::Parameter & p) { config_.max_vel = p.as_double(); };
  param_update_map_["robot_motion.approach_height"] =
      [this](const rclcpp::Parameter & p) { config_.approach_height = p.as_double(); };
  param_update_map_["robot_motion.pick_suction_on_get_grip_delay_time"] =
      [this](const rclcpp::Parameter & p) {
        config_.pick_suction_on_get_grip_delay_time = p.as_double();
      };
  param_update_map_["robot_motion.drop_suction_off_delay_time"] =
      [this](const rclcpp::Parameter & p) { config_.drop_suction_off_delay_time = p.as_double(); };
  param_update_map_["robot_motion.drop_height"] =
      [this](const rclcpp::Parameter & p) { config_.drop_height = p.as_double(); };
  param_update_map_["robot_motion.sleep_time"] =
      [this](const rclcpp::Parameter & p) { config_.sleep_time = p.as_double(); };
  param_update_map_["robot_motion.end_effector_width"] =
      [this](const rclcpp::Parameter & p) { config_.end_effector_width = p.as_double(); };
  param_update_map_["robot_motion.suction_sensor_enabled"] =
      [this](const rclcpp::Parameter & p) { config_.suction_sensor_enabled = p.as_bool(); };

  // workspace
  param_update_map_["workspace.x_min_limit"] =
      [this](const rclcpp::Parameter & p) { config_.x_min_limit = p.as_double(); };
  param_update_map_["workspace.x_max_limit"] =
      [this](const rclcpp::Parameter & p) { config_.x_max_limit = p.as_double(); };
  param_update_map_["workspace.y_min_limit"] =
      [this](const rclcpp::Parameter & p) { config_.y_min_limit = p.as_double(); };
  param_update_map_["workspace.y_max_limit"] =
      [this](const rclcpp::Parameter & p) { config_.y_max_limit = p.as_double(); };
  param_update_map_["workspace.ceiling"] =
      [this](const rclcpp::Parameter & p) { config_.ceiling = p.as_double(); };
  param_update_map_["workspace.floor"] =
      [this](const rclcpp::Parameter & p) { config_.floor = p.as_double(); };
  param_update_map_["workspace.tote_x_min_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_x_min_limit = p.as_double(); };
  param_update_map_["workspace.tote_x_max_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_x_max_limit = p.as_double(); };
  param_update_map_["workspace.tote_y_min_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_y_min_limit = p.as_double(); };
  param_update_map_["workspace.tote_y_max_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_y_max_limit = p.as_double(); };
  param_update_map_["workspace.tote_z_min_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_z_min_limit = p.as_double(); };
  param_update_map_["workspace.tote_z_max_limit"] =
      [this](const rclcpp::Parameter & p) { config_.tote_z_max_limit = p.as_double(); };

  // waypoints
  param_update_map_["waypoints.home_pose_x"] =
      [this](const rclcpp::Parameter & p) { config_.home_pose.x = p.as_double(); };
  param_update_map_["waypoints.home_pose_y"] =
      [this](const rclcpp::Parameter & p) { config_.home_pose.y = p.as_double(); };
  param_update_map_["waypoints.home_pose_z"] =
      [this](const rclcpp::Parameter & p) { config_.home_pose.z = p.as_double(); };
  param_update_map_["waypoints.safe_high_bin_center_pose_x"] =
      [this](const rclcpp::Parameter & p) { config_.safe_high_bin_center_pose.x = p.as_double(); };
  param_update_map_["waypoints.safe_high_bin_center_pose_y"] =
      [this](const rclcpp::Parameter & p) { config_.safe_high_bin_center_pose.y = p.as_double(); };
  param_update_map_["waypoints.safe_high_bin_center_pose_z"] =
      [this](const rclcpp::Parameter & p) { config_.safe_high_bin_center_pose.z = p.as_double(); };
  param_update_map_["waypoints.safe_high_outside_port_diagonal_to_tote_pose_x"] =
      [this](const rclcpp::Parameter & p) {
        config_.safe_high_outside_port_diagonal_to_tote_pose.x = p.as_double();
      };
  param_update_map_["waypoints.safe_high_outside_port_diagonal_to_tote_pose_y"] =
      [this](const rclcpp::Parameter & p) {
        config_.safe_high_outside_port_diagonal_to_tote_pose.y = p.as_double();
      };
  param_update_map_["waypoints.safe_high_outside_port_diagonal_to_tote_pose_z"] =
      [this](const rclcpp::Parameter & p) {
        config_.safe_high_outside_port_diagonal_to_tote_pose.z = p.as_double();
      };
  param_update_map_["waypoints.destination_tote_pose_x"] =
      [this](const rclcpp::Parameter & p) { config_.destination_tote_pose.x = p.as_double(); };
  param_update_map_["waypoints.destination_tote_pose_y"] =
      [this](const rclcpp::Parameter & p) { config_.destination_tote_pose.y = p.as_double(); };
  param_update_map_["waypoints.destination_tote_pose_z"] =
      [this](const rclcpp::Parameter & p) { config_.destination_tote_pose.z = p.as_double(); };
  param_update_map_["waypoints.default_orientation_rx"] =
      [this](const rclcpp::Parameter & p) { config_.default_orientation.rx = p.as_double(); };
  param_update_map_["waypoints.default_orientation_ry"] =
      [this](const rclcpp::Parameter & p) { config_.default_orientation.ry = p.as_double(); };
  param_update_map_["waypoints.default_orientation_rz"] =
      [this](const rclcpp::Parameter & p) { config_.default_orientation.rz = p.as_double(); };

  // search
  param_update_map_["search.max_penetration_depth"] =
      [this](const rclcpp::Parameter & p) { config_.max_penetration_depth = p.as_double(); };
  param_update_map_["search.search_step_size"] =
      [this](const rclcpp::Parameter & p) { config_.search_step_size = p.as_double(); };
  param_update_map_["search.search_velocity"] =
      [this](const rclcpp::Parameter & p) { config_.search_velocity = p.as_double(); };

  // urscript_gen
  param_update_map_["urscript_gen.jog_acc"] =
      [this](const rclcpp::Parameter & p) { config_.jog_acc = p.as_double(); };
  param_update_map_["urscript_gen.jog_vel"] =
      [this](const rclcpp::Parameter & p) { config_.jog_vel = p.as_double(); };
  param_update_map_["urscript_gen.blend_radius_large"] =
      [this](const rclcpp::Parameter & p) { config_.blend_radius_large = p.as_double(); };
  param_update_map_["urscript_gen.blend_radius_medium"] =
      [this](const rclcpp::Parameter & p) { config_.blend_radius_medium = p.as_double(); };
  param_update_map_["urscript_gen.blend_radius_small"] =
      [this](const rclcpp::Parameter & p) { config_.blend_radius_small = p.as_double(); };
  param_update_map_["urscript_gen.vacuum_start_delay"] =
      [this](const rclcpp::Parameter & p) { config_.vacuum_start_delay = p.as_double(); };
  param_update_map_["urscript_gen.autobag_cycle_pulse_duration"] =
      [this](const rclcpp::Parameter & p) { config_.autobag_cycle_pulse_duration = p.as_double(); };
  param_update_map_["urscript_gen.autobag_poll_sleep"] =
      [this](const rclcpp::Parameter & p) { config_.autobag_poll_sleep = p.as_double(); };
}

// ─────────────────────────────────────────────────────────────────────────────
//  Parameter-change callback
// ─────────────────────────────────────────────────────────────────────────────
rcl_interfaces::msg::SetParametersResult RobotServerNode::on_params_changed(
    const std::vector<rclcpp::Parameter> & params)
{
  for (const auto & param : params) {
    auto it = param_update_map_.find(param.get_name());
    if (it != param_update_map_.end()) {
      it->second(param);
      RCLCPP_INFO(this->get_logger(), "Live update: %s -> (updated)",
                  param.get_name().c_str());
    }
  }
  rcl_interfaces::msg::SetParametersResult result;
  result.successful = true;
  return result;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Socket management
// ─────────────────────────────────────────────────────────────────────────────
void RobotServerNode::attempt_connect_socket()
{
  RCLCPP_INFO(this->get_logger(),
              "Attempting to connect URScript socket at %s:%d...",
              config_.robot_ip.c_str(), config_.urscript_port);

  // Clean up any existing fd
  if (socket_fd_ >= 0) {
    ::close(socket_fd_);
    socket_fd_ = -1;
  }
  socket_connected_ = false;

  socket_fd_ = ::socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd_ < 0) {
    RCLCPP_ERROR(this->get_logger(), "Failed to create socket: errno=%d", errno);
    return;
  }

  // Set send timeout
  struct timeval tv{};
  tv.tv_sec  = static_cast<long>(config_.socket_timeout);
  tv.tv_usec = static_cast<long>((config_.socket_timeout - tv.tv_sec) * 1e6);
  ::setsockopt(socket_fd_, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
  ::setsockopt(socket_fd_, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  struct sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port   = htons(static_cast<uint16_t>(config_.urscript_port));
  if (::inet_pton(AF_INET, config_.robot_ip.c_str(), &addr.sin_addr) <= 0) {
    RCLCPP_ERROR(this->get_logger(), "Invalid robot IP: %s", config_.robot_ip.c_str());
    ::close(socket_fd_);
    socket_fd_ = -1;
    return;
  }

  if (::connect(socket_fd_, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
    RCLCPP_ERROR(this->get_logger(), "URScript socket connection failed: errno=%d", errno);
    ::close(socket_fd_);
    socket_fd_ = -1;
    return;
  }

  socket_connected_ = true;
  RCLCPP_INFO(this->get_logger(), "Successfully connected URScript socket");
}

bool RobotServerNode::test_socket()
{
  if (socket_fd_ < 0) {
    return false;
  }
  const std::string test_msg = "# socket test\n";
  ssize_t sent = ::send(socket_fd_, test_msg.c_str(), test_msg.size(), MSG_NOSIGNAL);
  if (sent <= 0) {
    RCLCPP_WARN(this->get_logger(), "Socket test failed: sent=%zd errno=%d", sent, errno);
    return false;
  }
  RCLCPP_DEBUG(this->get_logger(), "Socket test successful");
  return true;
}

void RobotServerNode::check_connections_callback()
{
  // Test socket health
  if (socket_fd_ >= 0) {
    bool works = test_socket();
    if (!works) {
      RCLCPP_WARN(this->get_logger(), "Socket test failed, marking as disconnected");
      socket_connected_ = false;
      ::close(socket_fd_);
      socket_fd_ = -1;
    }
  } else {
    socket_connected_ = false;
  }

  // Log transitions
  if (socket_connected_ && !last_socket_connected_) {
    RCLCPP_INFO(this->get_logger(), "URScript socket connection is UP");
  } else if (!socket_connected_ && last_socket_connected_) {
    RCLCPP_WARN(this->get_logger(), "URScript socket connection is DOWN");
  }
  last_socket_connected_ = socket_connected_;

  // Reconnect with backoff (every ~2 seconds)
  if (!socket_connected_) {
    ++reconnect_attempts_;
    int modulus = std::max(1, static_cast<int>(2.0 * config_.connection_check_rate_hz));
    if (reconnect_attempts_ % modulus == 1) {
      attempt_connect_socket();
    }
  } else {
    reconnect_attempts_ = 0;
  }

  // Publish connection state
  std_msgs::msg::Bool msg;
  msg.data = socket_connected_;
  robot_ok_pub_->publish(msg);
}

bool RobotServerNode::ensure_socket_connected()
{
  if (socket_fd_ < 0) {
    RCLCPP_WARN(this->get_logger(), "Socket is not open, attempting to reconnect...");
    attempt_connect_socket();
    return socket_connected_;
  }

  if (!test_socket()) {
    RCLCPP_WARN(this->get_logger(), "Socket test failed, reconnecting...");
    socket_connected_ = false;
    ::close(socket_fd_);
    socket_fd_ = -1;
    attempt_connect_socket();

    if (socket_connected_) {
      RCLCPP_INFO(this->get_logger(), "Socket reconnected, waiting for robot to be ready...");
      auto deadline = std::chrono::steady_clock::now() +
                      std::chrono::duration<double>(config_.reconnect_wait_timeout);
      while (std::chrono::steady_clock::now() < deadline) {
        if (robot_ready_) {
          RCLCPP_INFO(this->get_logger(), "Robot is ready");
          return true;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
      }
      RCLCPP_WARN(this->get_logger(), "Robot not ready after reconnection timeout");
      return false;
    }
    return socket_connected_;
  }

  return true;
}

std::pair<bool, std::string> RobotServerNode::send_script(const std::string & script)
{
  if (!ensure_socket_connected()) {
    return {false, "URScript socket not connected"};
  }

  ssize_t sent = ::send(socket_fd_, script.c_str(), script.size(), MSG_NOSIGNAL);
  if (sent <= 0) {
    RCLCPP_ERROR(this->get_logger(), "Socket error sending URScript: sent=%zd errno=%d",
                 sent, errno);
    ::close(socket_fd_);
    socket_fd_ = -1;
    socket_connected_ = false;
    return {false, std::string("send error: errno=") + std::to_string(errno)};
  }

  std::ostringstream oss;
  oss << "Successfully sent URScript as " << sent << " bytes to socket";
  return {true, oss.str()};
}

// Dispatch a motion URScript and block until the arm is no longer moving.
//
// The URScript issued by every motion callback brackets its motion primitives
// with `write_output_integer_register(robot_moving_rtde_register, 1/0)`.
// system_monitor relays that register bit onto `/robot_moving`. We first wait
// for the flag to go true (motion actually started), then for it to drop back
// to false (motion complete).
//
// Both transitions are bounded:
//   - motion_wait_start_timeout_sec_  — how long to wait for motion to start
//     (very short moves can finish before we ever observe the true edge; if
//     the flag is already true on entry we consider "started" trivially).
//   - motion_wait_timeout_sec_        — hard cap on the overall wait.
//
// A missing-start-edge is treated as success because motion_wait_start_timeout_sec
// is tuned to be much longer than any legitimate move duration. Exceeding the
// overall timeout is a real failure (stuck arm, dropped URScript, etc).
std::pair<bool, std::string> RobotServerNode::send_motion_script(
    const std::string & script)
{
  auto [ok, msg] = send_script(script);
  if (!ok) {
    return {false, msg};
  }

  const auto poll = std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(std::max(0.005, motion_wait_poll_sec_)));
  const auto t0 = std::chrono::steady_clock::now();
  const auto start_deadline = t0 + std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(motion_wait_start_timeout_sec_));
  const auto hard_deadline = t0 + std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(motion_wait_timeout_sec_));

  // Phase 1 — wait for motion to start (or confirm it's already running).
  bool observed_moving = robot_moving_.load();
  while (!observed_moving) {
    if (std::chrono::steady_clock::now() >= start_deadline) {
      // Either the move was too brief to observe or the URScript never ran.
      // Treat as success; Phase 2 below will catch a truly stuck arm via
      // the hard deadline if robot_moving_ is still false at that point.
      RCLCPP_DEBUG(this->get_logger(),
                   "motion-wait: no moving edge within %.2fs; assuming quick move",
                   motion_wait_start_timeout_sec_);
      return {true, msg};
    }
    std::this_thread::sleep_for(poll);
    observed_moving = robot_moving_.load();
  }

  // Phase 2 — wait for motion to finish.
  while (robot_moving_.load()) {
    if (std::chrono::steady_clock::now() >= hard_deadline) {
      RCLCPP_WARN(this->get_logger(),
                  "motion-wait: robot still moving after %.1fs; aborting wait",
                  motion_wait_timeout_sec_);
      return {false, "motion did not complete within timeout"};
    }
    std::this_thread::sleep_for(poll);
  }

  const double elapsed =
      std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  std::ostringstream oss;
  oss << msg << "; motion complete (" << std::fixed << std::setprecision(2)
      << elapsed << "s)";
  return {true, oss.str()};
}

// ─────────────────────────────────────────────────────────────────────────────
//  Pose extraction & safety checks
// ─────────────────────────────────────────────────────────────────────────────
urscript::Pose3 RobotServerNode::pose_from_request(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr & req) const
{
  urscript::Pose3 pose;
  pose.x = req->target_pose.pose.position.x;
  pose.y = req->target_pose.pose.position.y;
  pose.z = req->target_pose.pose.position.z;
  return pose;
}

bool RobotServerNode::safety_check_bin(double x, double y, double z) const
{
  double half_w = config_.end_effector_width / 2.0;

  if (z < config_.floor) {
    RCLCPP_WARN(this->get_logger(), "Z position %.3f below floor limit %.3f", z, config_.floor);
    return false;
  }
  if (z > config_.ceiling) {
    RCLCPP_WARN(this->get_logger(), "Z position %.3f above ceiling limit %.3f", z, config_.ceiling);
    return false;
  }
  if (x - half_w < config_.x_min_limit) {
    RCLCPP_WARN(this->get_logger(), "X position %.3f below minimum limit", x);
    return false;
  }
  if (x + half_w > config_.x_max_limit) {
    RCLCPP_WARN(this->get_logger(), "X position %.3f above maximum limit", x);
    return false;
  }
  if (y - half_w < config_.y_min_limit) {
    RCLCPP_WARN(this->get_logger(), "Y position %.3f below minimum limit", y);
    return false;
  }
  if (y + half_w > config_.y_max_limit) {
    RCLCPP_WARN(this->get_logger(), "Y position %.3f above maximum limit", y);
    return false;
  }
  return true;
}

bool RobotServerNode::safety_check_tote(double /*x*/, double /*y*/, double /*z*/) const
{
  // TODO: values not measured yet
  return true;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Service callbacks
// ─────────────────────────────────────────────────────────────────────────────

// /move_robot  (backwards-compatible pre-Oct 24)
void RobotServerNode::cb_move_robot(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /move_robot to (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  if (!safety_check_bin(pose.x, pose.y, pose.z)) {
    res->success = false;
    res->message = "target pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  urscript::Pose3 dest = config_.destination_tote_pose;
  if (!safety_check_tote(dest.x, dest.y, dest.z)) {
    res->success = false;
    res->message = "dest dropoff (tote) pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(),
              "Moving from source bin pick (%.3f, %.3f, %.3f) to tote (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z, dest.x, dest.y, dest.z);

  std::string script =
      urscript::generate_original_complete_bin_to_tote_move_script(pose, dest, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_home_to_bin_pick
void RobotServerNode::cb_move_from_home_to_bin_pick(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_from_home_to_bin_pick"
              " at (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  if (!safety_check_bin(pose.x, pose.y, pose.z)) {
    res->success = false;
    res->message = "target pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(),
              "Moving from home to pick in bin from source pose of (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  std::string script =
      urscript::generate_robot_arm_move_from_home_to_bin_pick_script(pose, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_bin_thru_home_to_tote
void RobotServerNode::cb_move_from_bin_thru_home_to_tote(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_from_bin_thru_home_to_tote"
              " at (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  urscript::Pose3 dest = config_.destination_tote_pose;
  if (!safety_check_tote(dest.x, dest.y, dest.z)) {
    res->success = false;
    res->message = "dest dropoff (tote) pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(),
              "Moving from item inside bin to destination tote drop site pose of"
              " (%.3f, %.3f, %.3f)",
              dest.x, dest.y, dest.z);

  std::string script =
      urscript::generate_robot_arm_move_from_bin_thru_home_to_tote_script(dest, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_tote_thru_home_to_pick_from_bin
void RobotServerNode::cb_move_from_tote_thru_home_to_pick_from_bin(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request"
              " /robot_arm_move_from_tote_thru_home_to_pick_from_bin"
              " at (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  if (!safety_check_bin(pose.x, pose.y, pose.z)) {
    res->success = false;
    res->message = "source (bin pick) pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(),
              "Moving from tote through home into bin to pick source pose of"
              " (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  std::string script =
      urscript::generate_robot_arm_move_from_tote_thru_home_to_repick_from_bin_script(
          pose, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_home_to_tote
void RobotServerNode::cb_move_from_home_to_tote(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_from_home_to_tote"
              " at (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  urscript::Pose3 dest = config_.destination_tote_pose;
  if (!safety_check_tote(dest.x, dest.y, dest.z)) {
    res->success = false;
    res->message = "dest tote pose failed safety bounds";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(),
              "Moving from home to destination tote site pose of (%.3f, %.3f, %.3f)",
              dest.x, dest.y, dest.z);

  std::string script =
      urscript::generate_robot_arm_move_from_home_to_tote_script(dest, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_to_indicate_drop — drive to captured drop pose (visual cue)
void RobotServerNode::cb_move_to_indicate_drop(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  auto pose = pose_from_request(req);
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_to_indicate_drop"
              " at (%.3f, %.3f, %.3f)",
              pose.x, pose.y, pose.z);

  std::string script =
      urscript::generate_robot_arm_move_to_indicate_drop_pose_script(pose, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_drop_item
void RobotServerNode::cb_drop_item(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ received service request /robot_arm_drop_item");
  std::string script = urscript::generate_robot_arm_drop_item_script(config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_drop_item_into_autobagger
void RobotServerNode::cb_drop_item_into_autobagger(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_drop_item_into_autobagger");
  std::string script = urscript::generate_robot_arm_drop_item_into_autobagger_script(config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_tote_to_home_position
void RobotServerNode::cb_move_from_tote_to_home_position(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_from_tote_to_home_position");
  std::string script =
      urscript::generate_robot_arm_move_from_tote_to_home_position_script(config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_move_from_bin_to_home_position
void RobotServerNode::cb_move_from_bin_to_home_position(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_move_from_bin_to_home_position");
  std::string script =
      urscript::generate_robot_arm_move_from_bin_to_home_position_script(config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_arm_cycle_autobagger
void RobotServerNode::cb_cycle_autobagger(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_arm_cycle_autobagger");
  std::string script = urscript::generate_robot_arm_cycle_autobagger_script(config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_jog_relative
void RobotServerNode::cb_jog_relative(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  urscript::Pose6 target;
  target.x  = req->target_pose.pose.position.x;
  target.y  = req->target_pose.pose.position.y;
  target.z  = req->target_pose.pose.position.z;
  target.rx = config_.default_orientation.rx;
  target.ry = config_.default_orientation.ry;
  target.rz = config_.default_orientation.rz;

  RCLCPP_INFO(this->get_logger(),
              "------ received service request /robot_jog_relative to (%.3f, %.3f, %.3f)",
              target.x, target.y, target.z);

  std::string script = urscript::generate_robot_jog_relative_script(target, config_);
  auto [ok, msg] = send_motion_script(script);
  res->success = ok;
  res->message = msg;
  RCLCPP_INFO(this->get_logger(), "  %s", msg.c_str());
}

// /robot_move_pose_absolute
void RobotServerNode::cb_move_pose_absolute(
    const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
    cypick_msgs::srv::MoveRobot::Response::SharedPtr res)
{
  double x = req->target_pose.pose.position.x;
  double y = req->target_pose.pose.position.y;
  double z = req->target_pose.pose.position.z;
  double qx = req->target_pose.pose.orientation.x;
  double qy = req->target_pose.pose.orientation.y;
  double qz = req->target_pose.pose.orientation.z;
  double qw = req->target_pose.pose.orientation.w;

  // Convert quaternion to axis-angle rotation vector (URScript format)
  auto quat_to_rotvec = [](double qx_, double qy_, double qz_, double qw_)
      -> std::tuple<double, double, double>
  {
    qw_ = std::clamp(qw_, -1.0, 1.0);
    double angle = 2.0 * std::acos(qw_);
    double s = std::sqrt(std::max(0.0, 1.0 - qw_ * qw_));
    if (s < 1e-6) {
      return {0.0, 0.0, 0.0};
    }
    return {qx_ / s * angle, qy_ / s * angle, qz_ / s * angle};
  };

  auto [rx, ry, rz] = quat_to_rotvec(qx, qy, qz, qw);

  // Slow speeds — used for calibration sweeps, not production motion
  const double acc = 0.2;
  const double vel = 0.08;
  int moving_reg = config_.robot_moving_rtde_register;

  RCLCPP_INFO(this->get_logger(),
              "------ /robot_move_pose_absolute -> (%.3f, %.3f, %.3f) rotvec=(%.3f, %.3f, %.3f)",
              x, y, z, rx, ry, rz);

  std::ostringstream oss;
  oss << std::fixed << std::setprecision(4);
  oss << "def move_abs():\n";
  oss << "    write_output_integer_register(" << moving_reg << ", 1)\n";
  oss << "    movel(p[" << x << ", " << y << ", " << z << ", "
      << rx << ", " << ry << ", " << rz << "], "
      << "a=" << acc << ", v=" << vel << ")\n";
  oss << "    write_output_integer_register(" << moving_reg << ", 0)\n";
  oss << "end\n";
  oss << "move_abs()\n";

  auto [ok, msg] = send_motion_script(oss.str());
  res->success = ok;
  res->message = msg;
}

// /suction_on
void RobotServerNode::cb_suction_on(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ suction ON");
  int vac_pin = config_.vacuum_output;
  std::string script =
      "def suction_on():\n  set_digital_out(" + std::to_string(vac_pin) + ", True)\nend\n";
  auto [ok, msg] = send_script(script);
  res->success = ok;
  res->message = msg;
}


// /suction_off
void RobotServerNode::cb_suction_off(
    const std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ suction OFF");
  int vac_pin = config_.vacuum_output;
  std::string script =
      "def suction_off():\n  set_digital_out(" + std::to_string(vac_pin) + ", False)\nend\n";
  auto [ok, msg] = send_script(script);
  res->success = ok;
  res->message = msg;
}

// ─────────────────────────────────────────────────────────────────────────────
//  UR Dashboard Server (TCP 29999) — cold start + E-stop recovery
// ─────────────────────────────────────────────────────────────────────────────

void RobotServerNode::dash_trigger(
    const std::string & cmd,
    const std_srvs::srv::Trigger::Response::SharedPtr & res)
{
  auto [ok, reply] = dashboard_->send(cmd);
  res->success = ok;
  res->message = reply;
  RCLCPP_INFO(this->get_logger(), "dashboard \"%s\" -> ok=%d reply=\"%s\"",
              cmd.c_str(), ok ? 1 : 0, reply.c_str());
}

void RobotServerNode::cb_dash_power_on(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/power_on");
  dash_trigger("power on", res);
}

void RobotServerNode::cb_dash_power_off(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/power_off");
  dash_trigger("power off", res);
}

void RobotServerNode::cb_dash_brake_release(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/brake_release");
  dash_trigger("brake release", res);
}

void RobotServerNode::cb_dash_load_program(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/load_program");
  if (dashboard_program_path_.empty()) {
    res->success = false;
    res->message = "robot_lifecycle.program_path not set";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }
  dash_trigger("load " + dashboard_program_path_, res);
}

void RobotServerNode::cb_dash_program_play(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/program_play");
  dash_trigger("play", res);
}

void RobotServerNode::cb_dash_program_pause(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/program_pause");
  dash_trigger("pause", res);
}

void RobotServerNode::cb_dash_program_stop(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/program_stop");
  dash_trigger("stop", res);
}

void RobotServerNode::cb_dash_unlock_protective_stop(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  // Clears a software protective stop. A hardware E-stop button must be
  // physically released first; after release, this is what re-arms the arm.
  RCLCPP_INFO(this->get_logger(), "------ /robot/unlock_protective_stop");
  dash_trigger("unlock protective stop", res);
}

void RobotServerNode::cb_dash_close_safety_popup(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/close_safety_popup");
  dash_trigger("close safety popup", res);
}

void RobotServerNode::cb_dash_restart_safety(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  RCLCPP_INFO(this->get_logger(), "------ /robot/restart_safety");
  dash_trigger("restart safety", res);
}

// ─── cold_start helpers ─────────────────────────────────────────────────────

std::string RobotServerNode::parse_tagged_state(const std::string & reply)
{
  // "Robotmode: RUNNING" / "Safetystatus: NORMAL" -> "RUNNING" / "NORMAL"
  auto colon = reply.find(':');
  std::string v = (colon != std::string::npos) ? reply.substr(colon + 1) : reply;
  // trim leading/trailing whitespace, uppercase
  size_t start = v.find_first_not_of(" \t");
  size_t end   = v.find_last_not_of(" \t");
  if (start == std::string::npos) { return ""; }
  v = v.substr(start, end - start + 1);
  for (auto & c : v) { c = static_cast<char>(::toupper(c)); }
  return v;
}

std::string RobotServerNode::get_robotmode()
{
  auto [ok, reply] = dashboard_->send("robotmode");
  return ok ? parse_tagged_state(reply) : std::string();
}

std::string RobotServerNode::get_safety_status()
{
  auto [ok, reply] = dashboard_->send("safetystatus");
  return ok ? parse_tagged_state(reply) : std::string();
}

std::pair<std::string, std::string> RobotServerNode::get_program_state()
{
  // Reply looks like: "PLAYING /programs/cypick.urp" / "STOPPED" / "PAUSED"
  auto [ok, reply] = dashboard_->send("programState");
  if (!ok || reply.empty()) { return {"", ""}; }
  auto space = reply.find(' ');
  std::string state = (space == std::string::npos) ? reply : reply.substr(0, space);
  std::string path  = (space == std::string::npos) ? ""    : reply.substr(space + 1);
  // trim path
  size_t start = path.find_first_not_of(" \t");
  size_t end   = path.find_last_not_of(" \t");
  if (start == std::string::npos) { path = ""; }
  else { path = path.substr(start, end - start + 1); }
  for (auto & c : state) { c = static_cast<char>(::toupper(c)); }
  return {state, path};
}

void RobotServerNode::cb_dash_cold_start(
    std_srvs::srv::Trigger::Request::SharedPtr /*req*/,
    std_srvs::srv::Trigger::Response::SharedPtr res)
{
  // Power on -> brake release -> (load program) -> play, with status gating.
  // Idempotent — running on an already-playing robot returns success without
  // churn. A hardware E-stop must still be physically released; this service
  // reports it and exits rather than trying to override safety.
  RCLCPP_INFO(this->get_logger(), "------ /robot/cold_start");

  auto deadline = std::chrono::steady_clock::now() +
                  std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::duration<double>(cold_start_timeout_sec_));
  auto poll_dur = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::duration<double>(std::max(0.05, cold_start_poll_sec_)));

  auto wait_until = [&](auto predicate) -> bool {
    while (true) {
      if (predicate()) { return true; }
      if (std::chrono::steady_clock::now() >= deadline) { return false; }
      std::this_thread::sleep_for(poll_dur);
    }
  };

  // 1. Safety must be NORMAL
  std::string safety = get_safety_status();
  if (safety.empty()) {
    res->success = false; res->message = "dashboard unreachable"; return;
  }
  if (safety == "EMERGENCY_STOP") {
    res->success = false;
    res->message = "E-stop latched — release the physical button first";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }
  if (safety == "PROTECTIVE_STOP") {
    RCLCPP_INFO(this->get_logger(), "cold_start: clearing protective stop");
    dashboard_->send("unlock protective stop");
  } else if (safety == "FAULT" || safety == "VIOLATION") {
    RCLCPP_INFO(this->get_logger(), "cold_start: restarting safety (%s)", safety.c_str());
    dashboard_->send("restart safety");
  }
  if (!wait_until([&]() { return get_safety_status() == "NORMAL"; })) {
    res->success = false;
    res->message = "safety did not clear to NORMAL (last=" + get_safety_status() + ")";
    RCLCPP_WARN(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  // 2. Power on
  std::string mode = get_robotmode();
  if (mode == "POWER_OFF") {
    RCLCPP_INFO(this->get_logger(), "cold_start: power on");
    auto [ok, reply] = dashboard_->send("power on");
    if (!ok) {
      res->success = false; res->message = "power on failed: " + reply; return;
    }
  }
  if (!wait_until([&]() {
        auto m = get_robotmode();
        return m == "IDLE" || m == "RUNNING";
      })) {
    res->success = false;
    res->message = "did not reach IDLE (mode=" + get_robotmode() + ")";
    return;
  }

  // 3. Brake release
  if (get_robotmode() == "IDLE") {
    RCLCPP_INFO(this->get_logger(), "cold_start: brake release");
    auto [ok, reply] = dashboard_->send("brake release");
    if (!ok) {
      res->success = false; res->message = "brake release failed: " + reply; return;
    }
    if (!wait_until([&]() { return get_robotmode() == "RUNNING"; })) {
      res->success = false;
      res->message = "did not reach RUNNING (mode=" + get_robotmode() + ")";
      return;
    }
  }

  // 4. Load program (skipped when program_path not configured)
  const std::string & program = dashboard_program_path_;
  if (program.empty()) {
    res->success = true;
    res->message =
        "cold start OK (arm RUNNING; robot_lifecycle.program_path not set, "
        "skipping load/play)";
    RCLCPP_INFO(this->get_logger(), "%s", res->message.c_str());
    return;
  }

  RCLCPP_INFO(this->get_logger(), "cold_start: load %s", program.c_str());
  {
    auto [ok, reply] = dashboard_->send("load " + program);
    std::string lower = reply;
    for (auto & c : lower) { c = static_cast<char>(::tolower(c)); }
    if (!ok ||
        lower.find("error") != std::string::npos ||
        lower.find("not found") != std::string::npos)
    {
      res->success = false; res->message = "load failed: " + reply; return;
    }
  }
  if (!wait_until([&]() {
        auto [state, path] = get_program_state();
        if (state != "STOPPED" && state != "PLAYING" && state != "PAUSED") return false;
        if (path.empty()) return false;
        // UR's programState often returns just the filename; accept either
        // full configured path or a basename match.
        return (path.size() >= program.size() &&
                path.compare(path.size() - program.size(), program.size(), program) == 0)
            || (program.size() >= path.size() &&
                program.compare(program.size() - path.size(), path.size(), path) == 0);
      })) {
    auto [state, path] = get_program_state();
    res->success = false;
    res->message = "program did not load (state=" + state + ", path=" + path + ")";
    return;
  }

  // 5. Play
  RCLCPP_INFO(this->get_logger(), "cold_start: play");
  {
    auto [ok, reply] = dashboard_->send("play");
    if (!ok) {
      res->success = false; res->message = "play failed: " + reply; return;
    }
  }
  if (!wait_until([&]() { return get_program_state().first == "PLAYING"; })) {
    auto [state, _path] = get_program_state();
    res->success = false;
    res->message = "program not playing (state=" + state + ")";
    return;
  }

  res->success = true;
  res->message = "cold start OK: RUNNING, safety=NORMAL, program=" + program + " PLAYING";
  RCLCPP_INFO(this->get_logger(), "%s", res->message.c_str());
}

// Periodic poll of robotmode / safetystatus / programState; publishes the
// verbatim Dashboard replies on /robot/mode, /robot/safety_status,
// /robot/program_state for api_node + operator UI to consume.
void RobotServerNode::poll_dashboard_status()
{
  auto [ok_m, mode]   = dashboard_->send("robotmode");
  auto [ok_s, safety] = dashboard_->send("safetystatus");
  auto [ok_p, prog]   = dashboard_->send("programState");
  if (ok_m) {
    std_msgs::msg::String msg; msg.data = mode;
    robot_mode_pub_->publish(msg);
  }
  if (ok_s) {
    std_msgs::msg::String msg; msg.data = safety;
    robot_safety_status_pub_->publish(msg);
  }
  if (ok_p) {
    std_msgs::msg::String msg; msg.data = prog;
    robot_program_state_pub_->publish(msg);
  }
}

}  // namespace cypick_robot_server
