#pragma once

#include <atomic>
#include <deque>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <std_msgs/msg/string.hpp>
#include <std_srvs/srv/trigger.hpp>

#include <cypick_msgs/srv/line_item.hpp>
#include <cypick_msgs/srv/resolve_error.hpp>
#include <cypick_msgs/msg/picker_state.hpp>

// Forward-declare cpp-httplib's Server to keep the heavy header out of public.
namespace httplib { class Server; }

namespace cypick_api_node
{

class ApiNode : public rclcpp::Node
{
public:
  ApiNode();
  ~ApiNode() override;

  // Block until shutdown — runs the HTTP server (or until rclcpp::ok() goes false).
  void serveForever();

  // Operator-intervention event types (public so free helpers can use them).
  struct PendingEvent {
    std::string event_id;
    std::string error_code;       // BIN_EMPTY | DROP | AUTOBAGGER
    int32_t     pick_number = 0;
    std::string machine_id;
    std::string context_json;     // raw JSON string from picker
    rclcpp::Time received_at;
  };
  struct ResolvedEvent {
    PendingEvent event;
    std::string  resolved_action;     // "fixed" | "abort"
    rclcpp::Time resolved_at;
    double       resolution_sec = 0.0;
  };

private:
  // ---- params ----
  std::string flask_host_;
  int flask_port_ = 5000;
  double service_wait_timeout_ = 2.0;
  double service_call_timeout_ = 160.0;
  double http_upstream_timeout_sec_ = 5.0;
  double http_form_resolve_timeout_sec_ = 10.0;
  double http_picker_reset_timeout_sec_ = 30.0;
  std::string upload_url_;
  std::string operator_html_path_;

  // ---- shared state cache ----
  struct State {
    std::atomic<bool> robot_ready{false};
    std::atomic<bool> autobagger_connected{false};
    std::atomic<bool> autobag_ready{false};
    std::atomic<bool> autobag_error{false};
    std::atomic<bool> autobagger_mode_on{false};
    std::atomic<bool> robot_moving{false};
    std::atomic<bool> bin_present{false};
    std::atomic<bool> drop_detector_connected{false};
    std::mutex strs_mu;
    std::string robot_mode;
    std::string robot_safety_status;
    std::string robot_program_state;
    std::string picker_state;
    // Live order context — set when /api/line_item starts a pick, cleared
    // when the call returns. Surfaced on /api/operator/status so the
    // operator UI can show SKU + "Pick X of N" while picking.
    std::string current_sku;
    int32_t     current_pick_current = 0;
    int32_t     current_pick_total   = 0;
  } state_;

  // ---- callback group for service clients (so async responses fire) ----
  rclcpp::CallbackGroup::SharedPtr client_cb_group_;

  // ---- subscribers ----
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_ready_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr autobagger_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr autobag_ready_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr autobag_error_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr robot_moving_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr bin_present_sub_;
  rclcpp::Subscription<std_msgs::msg::Bool>::SharedPtr drop_detector_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr robot_mode_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr safety_status_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr program_state_sub_;
  rclcpp::Subscription<std_msgs::msg::String>::SharedPtr picker_state_sub_;
  rclcpp::Subscription<cypick_msgs::msg::PickerState>::SharedPtr picker_state_full_sub_;

  // ---- pending operator-intervention event (mirrors picker's /picker/state) ----
  std::mutex                    events_mu_;
  std::optional<PendingEvent>   pending_event_;
  std::deque<ResolvedEvent>     recent_events_;
  static constexpr size_t       RECENT_EVENTS_MAX = 100;

  // ---- service clients (persistent) ----
  rclcpp::Client<cypick_msgs::srv::LineItem>::SharedPtr pick_client_;
  rclcpp::Client<cypick_msgs::srv::ResolveError>::SharedPtr resolve_error_client_;

  // ---- HTTP server ----
  std::unique_ptr<httplib::Server> http_;

  // setup helpers
  void setupRoutes();

  // route handlers
  std::string handleLineItem(const std::string & json_body, int & status);
  std::string handleOperatorStatus();
  std::string handleLifecycle(const std::string & action, int & status);
  std::string handleEventsPending();
  std::string handleEventsRecent(const std::string & date_filter);
  std::string handleEventsResolve(const std::string & event_id, const std::string & json_body, int & status);

  // /picker/state subscription handler
  void onPickerState(const cypick_msgs::msg::PickerState::SharedPtr m);

  // proxy helpers
  std::string httpGetProxy(const std::string & url, const std::string & query, int & status);
  std::string httpPostProxy(const std::string & url, const std::string & body, double timeout, int & status);

  // ROS service helpers
  // Returns: success, message
  std::pair<bool, std::string> callTrigger(const std::string & service_name,
                                           double wait_timeout, double call_timeout);
  // Returns: pointer to result (null on timeout/fail)
  cypick_msgs::srv::LineItem::Response::SharedPtr callLineItem(
    const cypick_msgs::srv::LineItem::Request::SharedPtr & req);
};

}  // namespace cypick_api_node
