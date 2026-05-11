#ifndef CYPICK_ROBOT_SERVER__ROBOT_SERVER_NODE_HPP_
#define CYPICK_ROBOT_SERVER__ROBOT_SERVER_NODE_HPP_

#include <atomic>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <cypick_msgs/srv/move_robot.hpp>
#include <rcl_interfaces/msg/set_parameters_result.hpp>

#include "cypick_robot_server/dashboard_client.hpp"
#include "cypick_robot_server/urscript_generator.hpp"

namespace cypick_robot_server
{

class RobotServerNode : public rclcpp::Node
{
public:
  RobotServerNode();
  ~RobotServerNode() override;

private:
  // ── Config ────────────────────────────────────────────────────────────────
  urscript::RobotConfig config_;

  // ── Socket state ──────────────────────────────────────────────────────────
  int  socket_fd_             = -1;
  bool socket_connected_      = false;
  bool last_socket_connected_ = false;
  int  reconnect_attempts_    = 0;

  // ── Robot state ───────────────────────────────────────────────────────────
  // Atomic because service callbacks (default callback group) poll these while
  // the state subscriptions update them from a separate callback group.
  std::atomic<bool> robot_ready_{false};
  std::atomic<bool> robot_moving_{false};

  // Motion-wait tuning (read from robot_motion.* params)
  double motion_wait_timeout_sec_       = 60.0;
  double motion_wait_start_timeout_sec_ = 2.0;
  double motion_wait_poll_sec_          = 0.05;

  // ── ROS entities ──────────────────────────────────────────────────────────
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_ready_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_moving_sub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr    robot_ok_pub_;
  rclcpp::TimerBase::SharedPtr                         connection_timer_;

  // Callback group for /robot_moving and /robot_ready subscriptions. Kept
  // separate from the default (service) group so that motion-wait logic
  // inside a service callback doesn't block the state updates it depends on.
  rclcpp::CallbackGroup::SharedPtr state_cb_group_;

  // Services
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_move_robot_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_home_to_bin_pick_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_bin_thru_home_to_tote_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_tote_thru_home_to_pick_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_home_to_tote_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_indicate_drop_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_drop_item_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_drop_item_autobagger_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_tote_to_home_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_bin_to_home_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_cycle_autobagger_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_jog_relative_;
  rclcpp::Service<cypick_msgs::srv::MoveRobot>::SharedPtr svc_move_pose_absolute_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_suction_on_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr      svc_suction_off_;

  // ── UR Dashboard Server (port 29999) — lifecycle + E-stop recovery ───────
  std::unique_ptr<DashboardClient> dashboard_;
  int         dashboard_port_          = 29999;
  double      dashboard_timeout_sec_   = 3.0;
  double      dashboard_poll_hz_       = 1.0;
  std::string dashboard_program_path_;
  double      cold_start_timeout_sec_  = 30.0;
  double      cold_start_poll_sec_     = 0.25;

  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_power_on_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_power_off_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_brake_release_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_load_program_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_program_play_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_program_pause_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_program_stop_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_unlock_protective_stop_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_close_safety_popup_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_restart_safety_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr svc_dash_cold_start_;

  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr robot_mode_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr robot_safety_status_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr robot_program_state_pub_;
  rclcpp::TimerBase::SharedPtr                        dashboard_status_timer_;

  // Parameter callback handle
  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_cb_handle_;

  // Live-update dispatch table (populated in constructor)
  std::unordered_map<std::string, std::function<void(const rclcpp::Parameter &)>>
      param_update_map_;

  // ── Private methods ───────────────────────────────────────────────────────
  void declare_and_load_parameters();

  rcl_interfaces::msg::SetParametersResult on_params_changed(
      const std::vector<rclcpp::Parameter> & params);

  void attempt_connect_socket();
  bool test_socket();
  void check_connections_callback();
  bool ensure_socket_connected();

  std::pair<bool, std::string> send_script(const std::string & script);

  // send_script + block until /robot_moving transitions True→False. Used by
  // every service that issues arm motion so the service response signals real
  // motion completion, not just TCP dispatch of URScript bytes.
  std::pair<bool, std::string> send_motion_script(const std::string & script);

  urscript::Pose3 pose_from_request(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr & req) const;

  bool safety_check_bin(double x, double y, double z) const;
  bool safety_check_tote(double x, double y, double z) const;

  // ── Service callbacks ─────────────────────────────────────────────────────
  void cb_move_robot(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_from_home_to_bin_pick(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_from_bin_thru_home_to_tote(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_from_tote_thru_home_to_pick_from_bin(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_from_home_to_tote(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_to_indicate_drop(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_drop_item(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_drop_item_into_autobagger(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_move_from_tote_to_home_position(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_move_from_bin_to_home_position(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_cycle_autobagger(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_jog_relative(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_move_pose_absolute(
      const cypick_msgs::srv::MoveRobot::Request::SharedPtr req,
      cypick_msgs::srv::MoveRobot::Response::SharedPtr res);

  void cb_suction_on(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  void cb_suction_off(
      const std_srvs::srv::Trigger::Request::SharedPtr req,
      std_srvs::srv::Trigger::Response::SharedPtr res);

  // ── Dashboard / lifecycle callbacks ──────────────────────────────────────
  void dash_trigger(const std::string & cmd,
                    const std_srvs::srv::Trigger::Response::SharedPtr & res);

  void cb_dash_power_on(std_srvs::srv::Trigger::Request::SharedPtr,
                        std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_power_off(std_srvs::srv::Trigger::Request::SharedPtr,
                         std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_brake_release(std_srvs::srv::Trigger::Request::SharedPtr,
                             std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_load_program(std_srvs::srv::Trigger::Request::SharedPtr,
                            std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_program_play(std_srvs::srv::Trigger::Request::SharedPtr,
                            std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_program_pause(std_srvs::srv::Trigger::Request::SharedPtr,
                             std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_program_stop(std_srvs::srv::Trigger::Request::SharedPtr,
                            std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_unlock_protective_stop(std_srvs::srv::Trigger::Request::SharedPtr,
                                      std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_close_safety_popup(std_srvs::srv::Trigger::Request::SharedPtr,
                                  std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_restart_safety(std_srvs::srv::Trigger::Request::SharedPtr,
                              std_srvs::srv::Trigger::Response::SharedPtr res);
  void cb_dash_cold_start(std_srvs::srv::Trigger::Request::SharedPtr,
                          std_srvs::srv::Trigger::Response::SharedPtr res);

  void poll_dashboard_status();

  // Cold-start helpers — parse verbatim Dashboard replies into enum-style
  // strings ("RUNNING", "NORMAL", "PLAYING").
  static std::string parse_tagged_state(const std::string & reply);
  std::string get_robotmode();
  std::string get_safety_status();
  std::pair<std::string, std::string> get_program_state();  // (state, path)
};

}  // namespace cypick_robot_server

#endif  // CYPICK_ROBOT_SERVER__ROBOT_SERVER_NODE_HPP_
