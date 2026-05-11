#pragma once

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/int32.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_srvs/srv/trigger.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>

#include <cypick_msgs/srv/line_item.hpp>
#include <cypick_msgs/srv/move_robot.hpp>
#include <cypick_msgs/srv/best_pick.hpp>
#include <cypick_msgs/srv/resolve_error.hpp>
#include <cypick_msgs/msg/grip_quality.hpp>
#include <cypick_msgs/msg/detection.hpp>
#include <cypick_msgs/msg/picker_state.hpp>

namespace cypick_picker
{

// State numbers (compatible with pick_recorder expectations)
enum State : int32_t {
  STATE_IDLE         = 0,
  STATE_WAITING_BIN  = 1,
  STATE_DETECTING    = 5,
  STATE_PICKING      = 6,
  STATE_TRANSPORTING = 10,
  STATE_DROPPING     = 18,
  STATE_DROP_SUCCESS = 20,
  STATE_BAGGING      = 22,
  STATE_ERROR        = 30,
  STATE_RESETTING    = 31,
  STATE_ABORTING     = 32,
  STATE_INDICATING_DROP_LOCATION = 33,
};

class PickerNode : public rclcpp::Node
{
public:
  PickerNode();

private:
  // ---- params ----
  bool require_bin_present_ = false;
  double pick_offset_x_ = -0.025, pick_offset_y_ = -0.005, pick_offset_z_ = 0.0;
  int max_consecutive_fails_ = 3;
  double service_wait_timeout_sec_ = 2.0;
  double service_call_poll_interval_sec_ = 0.1;
  double bin_present_timeout_sec_ = 60.0;
  double grip_check_delay_sec_ = 0.3;
  double drop_delay_sec_ = 0.5;
  double state_publish_rate_hz_ = 2.0;
  double error_report_timeout_sec_ = 660.0;
  double wms_close_bin_timeout_sec_ = 10.0;
  // Number of consecutive NO_GRIP samples in PICKING/TRANSPORTING required
  // to latch transit_grip_lost_. At system_monitor's default 10 Hz this
  // gives a 300 ms confirmation window — long enough to ignore single-sample
  // jitter at blend transitions, short enough to feel responsive.
  int transit_grip_lost_consec_ = 3;

  std::string wms_close_bin_url_;
  std::string wms_auth_token_;

  std::string robot_ip_;
  int urscript_port_ = 30002;
  int vacuum_pin_ = 4;
  int moving_reg_ = 12;
  int in_bin_reg_ = 13;

  double ws_x_min_, ws_x_max_, ws_y_min_, ws_y_max_, ws_floor_, ws_ceiling_;
  double home_x_, home_y_, home_z_;
  double safe_bin_x_, safe_bin_y_, safe_bin_z_;
  double safe_diag_x_, safe_diag_y_, safe_diag_z_;
  double ori_rx_, ori_ry_, ori_rz_;

  // ---- state ----
  std::mutex state_mu_;
  int32_t state_ = STATE_IDLE;
  std::atomic<bool> abort_flag_{false};
  std::atomic<bool> busy_{false};
  std::atomic<bool> bin_present_{false};
  std::atomic<bool> robot_ready_{false};
  std::atomic<bool> robot_ok_{false};
  std::atomic<bool> autobag_error_{false};
  std::atomic<bool> drop_verified_{false};
  std::atomic<int> grip_quality_{0};
  std::atomic<int> picks_completed_{0};
  std::atomic<int> picks_failed_{0};

  // Mid-transit suction-loss capture. Watcher in the grip-quality callback
  // debounces NO_GRIP samples while pick state is PICKING/TRANSPORTING and,
  // on confirmation, latches transit_grip_lost_ + drop_pose_{x,y,z} from
  // the most recent /robot_tcp_pose sample. Reset at the top of each pick.
  std::atomic<bool> transit_grip_lost_{false};
  int               grip_lost_consec_count_ = 0;   // touched only from grip cb
  std::mutex        drop_pose_mu_;
  double            drop_pose_x_ = 0.0;
  double            drop_pose_y_ = 0.0;
  double            drop_pose_z_ = 0.0;
  // Cached most recent TCP pose (xyz only) from /robot_tcp_pose. Atomics
  // are fine since only one writer (subscription cb) and one reader (grip cb).
  std::atomic<double> tcp_x_{0.0};
  std::atomic<double> tcp_y_{0.0};
  std::atomic<double> tcp_z_{0.0};

  // ---- callback groups ----
  rclcpp::CallbackGroup::SharedPtr pick_cb_group_;
  rclcpp::CallbackGroup::SharedPtr service_cb_group_;
  rclcpp::CallbackGroup::SharedPtr client_cb_group_;

  // ---- subscribers ----
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr bin_present_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_ready_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_ok_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr autobag_error_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr drop_verified_sub_;
  rclcpp::Subscription<cypick_msgs::msg::GripQuality>::SharedPtr grip_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PoseStamped>::SharedPtr tcp_pose_sub_;

  // ---- publishers ----
  rclcpp::Publisher<cypick_msgs::msg::PickerState>::SharedPtr state_pub_;
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr state_num_pub_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr legacy_state_pub_;
  rclcpp::Publisher<std_msgs::msg::Int32>::SharedPtr legacy_state_num_pub_;
  // Drives the Opta light tower via opta_bridge::bin_present_node, which
  // accepts {running, paused, stopped, error, off} on /andon/state.
  // last_andon_ stores the most recent value so publishState() can re-assert
  // it every tick — the Opta has no persistence and bin_present_node may
  // race startup with picker, so a heartbeat is the only reliable refresh.
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr andon_state_pub_;
  std::mutex                                          last_andon_mu_;
  std::string                                         last_andon_ = "running";
  rclcpp::TimerBase::SharedPtr state_timer_;

  // ---- pending operator intervention ----
  std::mutex             error_mu_;
  std::condition_variable error_cv_;
  std::string            pending_event_id_;       // empty when no error pending
  std::string            pending_error_code_;     // BIN_EMPTY | DROP | AUTOBAGGER
  std::string            pending_context_json_;
  int32_t                pending_pick_number_ = 0;
  rclcpp::Time           pending_started_at_;
  std::string            resolve_action_;         // set by /picker/resolve_error

  // Order context, captured when /picker/start_line_item arrives so every
  // reportError() can surface it on the operator banner.
  std::string            current_sku_;
  int32_t                current_pick_current_ = 0;
  int32_t                current_pick_total_ = 0;

  // ---- service clients ----
  rclcpp::Client<cypick_msgs::srv::BestPick>::SharedPtr best_pick_client_;
  std::unordered_map<std::string, rclcpp::Client<cypick_msgs::srv::MoveRobot>::SharedPtr> move_clients_;
  std::unordered_map<std::string, rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr> trigger_clients_;

  // ---- services ----
  rclcpp::Service<cypick_msgs::srv::LineItem>::SharedPtr pick_srv_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr reset_srv_;
  rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr status_srv_;
  rclcpp::Service<cypick_msgs::srv::ResolveError>::SharedPtr resolve_srv_;

  // ---- callbacks ----
  void pickCallback(
    const std::shared_ptr<cypick_msgs::srv::LineItem::Request> req,
    std::shared_ptr<cypick_msgs::srv::LineItem::Response> resp);
  void resetCallback(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> req,
    std::shared_ptr<std_srvs::srv::Trigger::Response> resp);
  void statusCallback(
    const std::shared_ptr<std_srvs::srv::Trigger::Request> req,
    std::shared_ptr<std_srvs::srv::Trigger::Response> resp);
  void resolveErrorCallback(
    const std::shared_ptr<cypick_msgs::srv::ResolveError::Request> req,
    std::shared_ptr<cypick_msgs::srv::ResolveError::Response> resp);

  // ---- pick loop ----
  std::pair<bool, std::string> pickLoop(
    int quantity, float expected_width, float expected_length,
    float tolerance_pct, const std::string & units, bool autobagger_mode);

  // ---- helpers ----
  void setState(int32_t s);
  int32_t getState();
  void publishState();
  std::string stateName(int32_t s) const;

  std::pair<bool, std::string> callMove(
    const std::string & svc, double x, double y, double z, double timeout_sec = 30.0);
  std::pair<bool, std::string> callTrigger(
    const std::string & svc, double timeout_sec = 30.0);

  // returns: success, detection (only valid if success), message
  struct BestPickResult {
    bool success;
    cypick_msgs::msg::Detection detection;
    std::string message;
  };
  BestPickResult callBestPick(
    float expected_width, float expected_length,
    float tolerance_pct, const std::string & units);

  bool checkGrip() const;

  void setAndon(bool green, bool amber, bool red);
  void sendUrScript(const std::string & script);

  // current → safe_diag → safe_high_bin_center → home. Used by
  // /picker/reset and by abortCleanup. Blocks ~6s (motion-wait sleep).
  void sendResetToHomeScript();

  // Post-Abort cleanup for BIN_EMPTY and NO_DROP_DETECTED: cycle the
  // autobagger (so partial-bag items get sealed) then drive home.
  // Failures during cleanup are logged and swallowed.
  void abortCleanup();

  // returns "fixed" or "abort" — BLOCKS up to error_report_timeout_sec_
  std::string reportError(const std::string & code, const std::string & context_json = "{}");
  void callWmsCloseBin();
};

}  // namespace cypick_picker
