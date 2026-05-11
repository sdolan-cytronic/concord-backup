// picker (C++) — pick-cycle state machine.
// Faithful port of cypick.picker (Python).
//
// Services:    /pick (LineItem), /picker/reset (Trigger), /picker/status (Trigger)
// Subscribes:  /bin_present, /robot_ready, /robot_ok_for_command, /suction_grasp_quality
// Publishes:   /picker/state, /picker/state_num, /line_item_state_machine_state*
//              (* = legacy-compat topics for the dashboard)

#include "cypick_picker/picker_node.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <thread>

#include <curl/curl.h>
#include <json/json.h>

#include <geometry_msgs/msg/pose_stamped.hpp>

using namespace std::chrono_literals;

namespace cypick_picker
{

// =====================================================================
// Construction
// =====================================================================
PickerNode::PickerNode() : Node("picker_node")
{
  // ---- declare params ----
  require_bin_present_           = declare_parameter<bool>("picker.require_bin_present", false);
  pick_offset_x_                 = declare_parameter<double>("picker.pick_offset_x", -0.025);
  pick_offset_y_                 = declare_parameter<double>("picker.pick_offset_y", -0.005);
  pick_offset_z_                 = declare_parameter<double>("picker.pick_offset_z", 0.0);
  max_consecutive_fails_         = declare_parameter<int>("picker.max_consecutive_fails", 3);
  service_wait_timeout_sec_      = declare_parameter<double>("picker.service_wait_timeout_sec", 2.0);
  service_call_poll_interval_sec_= declare_parameter<double>("picker.service_call_poll_interval_sec", 0.1);
  bin_present_timeout_sec_       = declare_parameter<double>("picker.bin_present_timeout_sec", 60.0);
  grip_check_delay_sec_          = declare_parameter<double>("picker.grip_check_delay_sec", 0.3);
  drop_delay_sec_                = declare_parameter<double>("picker.drop_delay_sec", 0.5);
  transit_grip_lost_consec_      = declare_parameter<int>("picker.transit_grip_lost_consec", 3);
  state_publish_rate_hz_         = declare_parameter<double>("picker.state_publish_rate_hz", 2.0);
  error_report_timeout_sec_      = declare_parameter<double>("picker.error_report_timeout_sec", 660.0);
  wms_close_bin_timeout_sec_     = declare_parameter<double>("picker.wms_close_bin_timeout_sec", 10.0);

  wms_close_bin_url_ = declare_parameter<std::string>(
    "network.wms_close_bin_url", "https://api.cytronic.ai/picker/complete/");
  wms_auth_token_    = declare_parameter<std::string>("network.wms_auth_token", "");

  robot_ip_      = declare_parameter<std::string>("network.robot_ip", "192.168.203.105");
  urscript_port_ = declare_parameter<int>("network.urscript_port", 30002);
  vacuum_pin_    = declare_parameter<int>("io_pins.vacuum_output", 4);
  moving_reg_    = declare_parameter<int>("io_pins.robot_moving_rtde_register", 12);
  in_bin_reg_    = declare_parameter<int>("io_pins.robot_in_or_over_bin_rtde_register", 13);

  ws_x_min_   = declare_parameter<double>("workspace.x_min_limit", -0.45);
  ws_x_max_   = declare_parameter<double>("workspace.x_max_limit",  0.25);
  ws_y_min_   = declare_parameter<double>("workspace.y_min_limit",  0.45);
  ws_y_max_   = declare_parameter<double>("workspace.y_max_limit",  0.9);
  ws_floor_   = declare_parameter<double>("workspace.floor",       -0.0427);
  ws_ceiling_ = declare_parameter<double>("workspace.ceiling",      0.32);

  home_x_     = declare_parameter<double>("waypoints.home_pose_x", 0.228);
  home_y_     = declare_parameter<double>("waypoints.home_pose_y", 0.424);
  home_z_     = declare_parameter<double>("waypoints.home_pose_z", 0.439);
  safe_bin_x_ = declare_parameter<double>("waypoints.safe_high_bin_center_pose_x", 0.017);
  safe_bin_y_ = declare_parameter<double>("waypoints.safe_high_bin_center_pose_y", 0.494);
  safe_bin_z_ = declare_parameter<double>("waypoints.safe_high_bin_center_pose_z", 0.489);
  safe_diag_x_ = declare_parameter<double>("waypoints.safe_high_outside_port_diagonal_to_tote_pose_x", 0.358);
  safe_diag_y_ = declare_parameter<double>("waypoints.safe_high_outside_port_diagonal_to_tote_pose_y", 0.059);
  safe_diag_z_ = declare_parameter<double>("waypoints.safe_high_outside_port_diagonal_to_tote_pose_z", 0.659);
  ori_rx_     = declare_parameter<double>("waypoints.default_orientation_rx", -3.14159);
  ori_ry_     = declare_parameter<double>("waypoints.default_orientation_ry", 0.0);
  ori_rz_     = declare_parameter<double>("waypoints.default_orientation_rz", 0.0);

  // ---- callback groups ----
  pick_cb_group_    = create_callback_group(rclcpp::CallbackGroupType::MutuallyExclusive);
  service_cb_group_ = create_callback_group(rclcpp::CallbackGroupType::Reentrant);
  client_cb_group_  = create_callback_group(rclcpp::CallbackGroupType::Reentrant);

  // ---- subscribers ----
  bin_present_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/bin_present", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ bin_present_ = m->data; });
  robot_ready_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/robot_ready", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ robot_ready_ = m->data; });
  robot_ok_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/robot_ok_for_command", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ robot_ok_ = m->data; });
  autobag_error_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/autobag_error", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ autobag_error_ = m->data; });
  drop_verified_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/drop_verified", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ drop_verified_ = m->data; });
  grip_sub_ = create_subscription<cypick_msgs::msg::GripQuality>(
    "/suction_grasp_quality", 10,
    [this](cypick_msgs::msg::GripQuality::SharedPtr m) {
      const int q = m->quality;
      grip_quality_ = q;
      // Mid-transit suction-loss watcher. Only active during TRANSPORTING.
      // STATE_PICKING covers the home→bin approach AND the pick itself —
      // vacuum is off for most of that, so NO_GRIP is the normal reading
      // and the watcher would falsely latch a pose along the approach path.
      // The existing at_bin checkGrip() catches "we never grabbed it" and
      // "lost grip immediately after pick" cases, so narrowing the watcher
      // to TRANSPORTING-only loses no coverage.
      const int32_t s = getState();
      const bool in_transit = (s == STATE_TRANSPORTING);
      const bool no_grip = (q == cypick_msgs::msg::GripQuality::NO_GRIP);

      if (!in_transit) {
        grip_lost_consec_count_ = 0;
        return;
      }
      if (!no_grip) {
        grip_lost_consec_count_ = 0;
        return;
      }
      // Already latched? Don't re-arm or overwrite the captured pose.
      if (transit_grip_lost_.load()) return;

      if (++grip_lost_consec_count_ >= transit_grip_lost_consec_) {
        // Latch pose under lock so the pickLoop reader sees a consistent xyz.
        {
          std::lock_guard<std::mutex> lk(drop_pose_mu_);
          drop_pose_x_ = tcp_x_.load();
          drop_pose_y_ = tcp_y_.load();
          drop_pose_z_ = tcp_z_.load();
        }
        transit_grip_lost_ = true;
        RCLCPP_WARN(get_logger(),
          "Mid-transit suction loss detected after %d consecutive NO_GRIP samples — "
          "captured drop pose (%.3f, %.3f, %.3f). Letting current motion finish.",
          grip_lost_consec_count_, tcp_x_.load(), tcp_y_.load(), tcp_z_.load());
      }
    });
  tcp_pose_sub_ = create_subscription<geometry_msgs::msg::PoseStamped>(
    "/robot_tcp_pose", 10,
    [this](geometry_msgs::msg::PoseStamped::SharedPtr m) {
      tcp_x_ = m->pose.position.x;
      tcp_y_ = m->pose.position.y;
      tcp_z_ = m->pose.position.z;
    });

  // ---- publishers + state timer ----
  // /picker/state is latched (transient_local) so subscribers (api_node) get
  // the current state on connect even after a restart.
  rclcpp::QoS state_qos(rclcpp::KeepLast(1));
  state_qos.transient_local().reliable();
  state_pub_            = create_publisher<cypick_msgs::msg::PickerState>("/picker/state", state_qos);
  state_num_pub_        = create_publisher<std_msgs::msg::Int32>("/picker/state_num", 10);
  legacy_state_pub_     = create_publisher<std_msgs::msg::String>("/line_item_state_machine_state", 10);
  legacy_state_num_pub_ = create_publisher<std_msgs::msg::Int32>("/line_item_state_machine_num", 10);
  // Latched so the Opta picks up the most recent state on (re)subscribe.
  rclcpp::QoS andon_qos(rclcpp::KeepLast(1));
  andon_qos.transient_local().reliable();
  andon_state_pub_      = create_publisher<std_msgs::msg::String>("/andon/state", andon_qos);
  auto period = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::duration<double>(1.0 / std::max(0.01, state_publish_rate_hz_)));
  state_timer_ = create_wall_timer(period, std::bind(&PickerNode::publishState, this));

  // ---- service clients (own callback group so async responses get processed) ----
  rclcpp::SubscriptionOptions opts;
  best_pick_client_ = create_client<cypick_msgs::srv::BestPick>(
    "/get_best_pick", rmw_qos_profile_services_default, client_cb_group_);

  for (const auto & svc : {
    "/robot_arm_move_from_home_to_bin_pick",
    "/robot_arm_move_from_bin_thru_home_to_tote",
    "/robot_arm_move_from_tote_thru_home_to_pick_from_bin",
    "/robot_arm_move_from_home_to_tote",
    "/robot_arm_move_to_indicate_drop",
    "/robot_jog_relative",
  }) {
    move_clients_[svc] = create_client<cypick_msgs::srv::MoveRobot>(
      svc, rmw_qos_profile_services_default, client_cb_group_);
  }
  for (const auto & svc : {
    "/robot_arm_drop_item",
    "/robot_arm_drop_item_into_autobagger",
    "/robot_arm_move_from_bin_to_home_position",
    "/robot_arm_move_from_tote_to_home_position",
    "/robot_arm_cycle_autobagger",
    "/suction_on", "/suction_off",
  }) {
    trigger_clients_[svc] = create_client<std_srvs::srv::Trigger>(
      svc, rmw_qos_profile_services_default, client_cb_group_);
  }

  // ---- services ----
  pick_srv_ = create_service<cypick_msgs::srv::LineItem>(
    "/pick",
    std::bind(&PickerNode::pickCallback, this, std::placeholders::_1, std::placeholders::_2),
    rmw_qos_profile_services_default, pick_cb_group_);
  reset_srv_ = create_service<std_srvs::srv::Trigger>(
    "/picker/reset",
    std::bind(&PickerNode::resetCallback, this, std::placeholders::_1, std::placeholders::_2),
    rmw_qos_profile_services_default, service_cb_group_);
  status_srv_ = create_service<std_srvs::srv::Trigger>(
    "/picker/status",
    std::bind(&PickerNode::statusCallback, this, std::placeholders::_1, std::placeholders::_2),
    rmw_qos_profile_services_default, service_cb_group_);
  resolve_srv_ = create_service<cypick_msgs::srv::ResolveError>(
    "/picker/resolve_error",
    std::bind(&PickerNode::resolveErrorCallback, this, std::placeholders::_1, std::placeholders::_2),
    rmw_qos_profile_services_default, service_cb_group_);

  curl_global_init(CURL_GLOBAL_DEFAULT);
  // Seed andon tower with current idle/ready state so it's not stuck on a
  // stale latched value from a previous run (or empty if Opta just rebooted).
  setAndon(true, false, false);
  RCLCPP_INFO(get_logger(), "Picker node ready — /pick, /picker/reset, /picker/status, /picker/resolve_error");
}

// =====================================================================
// State helpers
// =====================================================================
std::string PickerNode::stateName(int32_t s) const
{
  switch (s) {
    case STATE_IDLE:         return "IDLE";
    case STATE_WAITING_BIN:  return "WAITING_BIN";
    case STATE_DETECTING:    return "DETECTING";
    case STATE_PICKING:      return "PICKING";
    case STATE_TRANSPORTING: return "TRANSPORTING";
    case STATE_DROPPING:     return "DROPPING";
    case STATE_DROP_SUCCESS: return "DROP_SUCCESS";
    case STATE_BAGGING:      return "BAGGING";
    case STATE_ERROR:        return "ERROR";
    case STATE_RESETTING:    return "RESETTING";
    case STATE_ABORTING:     return "ABORTING";
    case STATE_INDICATING_DROP_LOCATION: return "INDICATING_DROP_LOCATION";
    default:                 return "UNKNOWN";
  }
}

void PickerNode::setState(int32_t s)
{
  std::lock_guard<std::mutex> lk(state_mu_);
  state_ = s;
}
int32_t PickerNode::getState()
{
  std::lock_guard<std::mutex> lk(state_mu_);
  return state_;
}

void PickerNode::publishState()
{
  int32_t s = getState();
  auto name = stateName(s);

  cypick_msgs::msg::PickerState ps;
  ps.timestamp = now();
  static char host[256] = {0};
  if (host[0] == 0) gethostname(host, sizeof(host) - 1);
  ps.machine_id = host;
  ps.context_json = "{}";

  // When in STATE_ERROR, surface the specific error code + event_id so api_node
  // can drive the operator UI without polling extra topics.
  {
    std::lock_guard<std::mutex> lk(error_mu_);
    if (s == STATE_ERROR && !pending_event_id_.empty()) {
      ps.state        = "ERROR_" + pending_error_code_;
      ps.event_id     = pending_event_id_;
      ps.pick_number  = pending_pick_number_;
      ps.context_json = pending_context_json_.empty() ? "{}" : pending_context_json_;
    } else {
      ps.state       = name;
      ps.event_id    = "";
      ps.pick_number = picks_completed_.load() + picks_failed_.load();
    }
  }

  state_pub_->publish(ps);

  std_msgs::msg::Int32 ni; ni.data = s;
  state_num_pub_->publish(ni);
  std_msgs::msg::String legacy; legacy.data = name;
  legacy_state_pub_->publish(legacy);
  legacy_state_num_pub_->publish(ni);

  // Andon heartbeat — re-assert the most recent setAndon() value so the Opta
  // can never drift out of sync (it survives picker/bin_present_node restarts
  // and a missed first message during the QoS handshake).
  if (andon_state_pub_) {
    std_msgs::msg::String andon;
    {
      std::lock_guard<std::mutex> lk(last_andon_mu_);
      andon.data = last_andon_;
    }
    andon_state_pub_->publish(andon);
  }
}

// =====================================================================
// Service-client wrappers — async + spin-poll with abort/timeout checks
// =====================================================================
namespace {
template <typename ClientT, typename ResultT>
bool waitFutureWithAbort(ClientT & future, const std::atomic<bool> & abort,
                         double poll_sec, double timeout_sec, ResultT * out_result)
{
  auto deadline = std::chrono::steady_clock::now() +
                  std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::duration<double>(timeout_sec));
  auto poll = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::duration<double>(poll_sec));
  while (true) {
    if (future.wait_for(poll) == std::future_status::ready) {
      *out_result = future.get();
      return true;
    }
    if (abort.load()) return false;
    if (std::chrono::steady_clock::now() > deadline) return false;
  }
}
}  // namespace

std::pair<bool, std::string>
PickerNode::callMove(const std::string & svc, double x, double y, double z, double timeout_sec)
{
  auto it = move_clients_.find(svc);
  if (it == move_clients_.end()) return {false, "No client for " + svc};
  auto & client = it->second;

  if (!client->wait_for_service(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(service_wait_timeout_sec_)))) {
    return {false, svc + " not available"};
  }

  auto req = std::make_shared<cypick_msgs::srv::MoveRobot::Request>();
  req->target_pose = geometry_msgs::msg::PoseStamped();
  req->target_pose.pose.position.x = x;
  req->target_pose.pose.position.y = y;
  req->target_pose.pose.position.z = z;
  req->target_pose.pose.orientation.w = 1.0;

  auto future = client->async_send_request(req);
  cypick_msgs::srv::MoveRobot::Response::SharedPtr result;
  if (!waitFutureWithAbort(future, abort_flag_,
                           service_call_poll_interval_sec_, timeout_sec, &result)) {
    return {false, abort_flag_.load() ? "aborted" : svc + " timed out"};
  }
  return {result->success, result->message};
}

std::pair<bool, std::string>
PickerNode::callTrigger(const std::string & svc, double timeout_sec)
{
  auto it = trigger_clients_.find(svc);
  if (it == trigger_clients_.end()) return {false, "No client for " + svc};
  auto & client = it->second;

  if (!client->wait_for_service(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(service_wait_timeout_sec_)))) {
    return {false, svc + " not available"};
  }
  auto future = client->async_send_request(std::make_shared<std_srvs::srv::Trigger::Request>());
  std_srvs::srv::Trigger::Response::SharedPtr result;
  if (!waitFutureWithAbort(future, abort_flag_,
                           service_call_poll_interval_sec_, timeout_sec, &result)) {
    return {false, abort_flag_.load() ? "aborted" : svc + " timed out"};
  }
  return {result->success, result->message};
}

PickerNode::BestPickResult
PickerNode::callBestPick(float ew, float el, float tol, const std::string & units)
{
  BestPickResult out{false, cypick_msgs::msg::Detection(), ""};
  if (!best_pick_client_->wait_for_service(std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::duration<double>(service_wait_timeout_sec_)))) {
    out.message = "best_pick service not available";
    return out;
  }
  auto req = std::make_shared<cypick_msgs::srv::BestPick::Request>();
  req->expected_width  = ew;
  req->expected_length = el;
  req->tolerance_pct   = tol;
  req->units           = units;

  auto future = best_pick_client_->async_send_request(req);
  cypick_msgs::srv::BestPick::Response::SharedPtr result;
  if (!waitFutureWithAbort(future, abort_flag_,
                           service_call_poll_interval_sec_, 30.0, &result)) {
    out.message = abort_flag_.load() ? "aborted" : "best_pick timed out";
    return out;
  }
  out.success = result->success;
  out.detection = result->detection;
  out.message = result->message;
  return out;
}

bool PickerNode::checkGrip() const
{
  return grip_quality_.load() >= 1;
}

// =====================================================================
// URScript via raw socket (Andon + reset script)
// =====================================================================
void PickerNode::sendUrScript(const std::string & script)
{
  int s = ::socket(AF_INET, SOCK_STREAM, 0);
  if (s < 0) {
    RCLCPP_WARN(get_logger(), "URScript socket() failed");
    return;
  }
  struct timeval tv{2, 0};
  setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
  setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(static_cast<uint16_t>(urscript_port_));
  if (inet_pton(AF_INET, robot_ip_.c_str(), &addr.sin_addr) <= 0) {
    RCLCPP_WARN(get_logger(), "URScript: bad robot_ip %s", robot_ip_.c_str());
    ::close(s);
    return;
  }
  if (::connect(s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0) {
    RCLCPP_WARN(get_logger(), "URScript connect failed");
    ::close(s);
    return;
  }
  ssize_t n = ::send(s, script.data(), script.size(), 0);
  if (n < 0) {
    RCLCPP_WARN(get_logger(), "URScript send failed");
  }
  ::close(s);
}

void PickerNode::setAndon(bool green, bool amber, bool red)
{
  // Drives the Opta tower via opta_bridge::bin_present_node on /andon/state.
  // Red wins over amber wins over green; nothing on -> off.
  if (!andon_state_pub_) return;
  std::string s = red ? "error" : amber ? "paused" : green ? "running" : "off";
  {
    std::lock_guard<std::mutex> lk(last_andon_mu_);
    last_andon_ = s;
  }
  std_msgs::msg::String msg;
  msg.data = s;
  andon_state_pub_->publish(msg);
}

// =====================================================================
// HTTP — error report + WMS close-bin
// =====================================================================
namespace {
}  // namespace

std::string
PickerNode::reportError(const std::string & code, const std::string & context_json)
{
  // event_id: hostname + monotonic-ns. Unique per error, easy to correlate in logs.
  char host[256] = {0};
  gethostname(host, sizeof(host) - 1);
  auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
              std::chrono::steady_clock::now().time_since_epoch()).count();
  std::string event_id = std::string(host) + "-" + std::to_string(ns);

  // Merge order context (sku, pick_current, pick_total) into the caller's
  // ctx so the operator banner can surface them. Done here rather than at
  // every reportError call site.
  Json::Value ctx;
  Json::CharReaderBuilder rb;
  std::string parse_err;
  std::unique_ptr<Json::CharReader> reader(rb.newCharReader());
  if (context_json.empty() ||
      !reader->parse(context_json.data(),
                     context_json.data() + context_json.size(), &ctx, &parse_err)) {
    ctx = Json::objectValue;
  }
  ctx["sku"]          = current_sku_;
  ctx["pick_current"] = current_pick_current_;
  ctx["pick_total"]   = current_pick_total_;
  Json::StreamWriterBuilder wb;
  wb["indentation"] = "";
  std::string enriched_ctx = Json::writeString(wb, ctx);

  {
    std::lock_guard<std::mutex> lk(error_mu_);
    pending_event_id_     = event_id;
    pending_error_code_   = code;
    pending_context_json_ = enriched_ctx;
    pending_pick_number_  = picks_completed_.load() + picks_failed_.load();
    pending_started_at_   = now();
    resolve_action_       = "";
  }
  setState(STATE_ERROR);
  setAndon(false, false, true);
  publishState();   // immediate publish so api_node sees the ERROR_* state without waiting for the timer
  RCLCPP_ERROR(get_logger(), "ERROR: %s [%s] — waiting for /picker/resolve_error",
               code.c_str(), event_id.c_str());

  // Block until /picker/resolve_error fires (or the timeout). Picker state cv
  // replaces the old long-poll HTTP wait. No external HTTP dependency.
  auto timeout_dur = std::chrono::duration<double>(error_report_timeout_sec_);
  std::string action;
  {
    std::unique_lock<std::mutex> lk(error_mu_);
    bool got = error_cv_.wait_for(lk, timeout_dur,
      [this]{ return !resolve_action_.empty() || abort_flag_.load(); });
    if (abort_flag_.load() && resolve_action_.empty()) {
      action = "abort";   // /picker/reset interrupted us — treat as abort
      RCLCPP_WARN(get_logger(), "Reset/abort interrupted operator wait — treating as abort");
    } else if (!got) {
      action = "abort";   // operator never responded — auto-abort
      RCLCPP_WARN(get_logger(), "Operator wait timed out (%.0fs) — auto-abort",
                  error_report_timeout_sec_);
    } else {
      action = resolve_action_;
    }
    pending_event_id_.clear();
    pending_error_code_.clear();
    pending_context_json_.clear();
    pending_pick_number_ = 0;
    resolve_action_.clear();
  }

  if (action == "fixed") {
    RCLCPP_INFO(get_logger(), "Operator: FIXED — resuming");
    setAndon(true, false, false);
    return "fixed";
  }
  if (action == "bagged") {
    RCLCPP_INFO(get_logger(), "Operator: BAGGED — item placed in autobagger by hand");
    setAndon(true, false, false);
    return "bagged";
  }
  RCLCPP_INFO(get_logger(), "Operator: ABORT — stopping");
  callWmsCloseBin();
  setAndon(false, false, true);
  return "abort";
}

// ---- /picker/resolve_error: operator's Fixed/Abort button arrives here ----
void PickerNode::resolveErrorCallback(
  const std::shared_ptr<cypick_msgs::srv::ResolveError::Request> req,
  std::shared_ptr<cypick_msgs::srv::ResolveError::Response> resp)
{
  std::lock_guard<std::mutex> lk(error_mu_);
  if (pending_event_id_.empty()) {
    resp->success = false;
    resp->message = "no pending event";
    return;
  }
  if (req->event_id != pending_event_id_) {
    resp->success = false;
    resp->message = "event_id mismatch";
    return;
  }
  if (req->action != "fixed" && req->action != "abort" && req->action != "bagged") {
    resp->success = false;
    resp->message = "action must be 'fixed', 'bagged', or 'abort'";
    return;
  }
  resolve_action_ = req->action;
  error_cv_.notify_all();
  resp->success = true;
  resp->message = "resolved as " + req->action;
}

void PickerNode::callWmsCloseBin()
{
  if (wms_auth_token_.empty()) return;
  CURL * curl = curl_easy_init();
  if (!curl) return;

  std::string auth_hdr = "Authorization: Token " + wms_auth_token_;
  struct curl_slist * headers = nullptr;
  headers = curl_slist_append(headers, auth_hdr.c_str());
  headers = curl_slist_append(headers, "Content-Type: application/json");

  curl_easy_setopt(curl, CURLOPT_URL, wms_close_bin_url_.c_str());
  curl_easy_setopt(curl, CURLOPT_POST, 1L);
  curl_easy_setopt(curl, CURLOPT_POSTFIELDS, "");
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, static_cast<long>(wms_close_bin_timeout_sec_));

  CURLcode rc = curl_easy_perform(curl);
  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);
  if (rc == CURLE_OK) {
    RCLCPP_INFO(get_logger(), "WMS close_bin sent");
  } else {
    RCLCPP_ERROR(get_logger(), "WMS close_bin failed: %s", curl_easy_strerror(rc));
  }
}

// =====================================================================
// /pick — main service (runs on its own callback-group thread)
// =====================================================================
void PickerNode::pickCallback(
  const std::shared_ptr<cypick_msgs::srv::LineItem::Request> req,
  std::shared_ptr<cypick_msgs::srv::LineItem::Response> resp)
{
  if (busy_.exchange(true)) {
    resp->success = false;
    resp->message = "Already picking";
    busy_ = true;  // keep busy as it was
    return;
  }
  abort_flag_ = false;
  picks_completed_ = 0;
  picks_failed_ = 0;
  current_sku_           = req->sku;
  current_pick_current_  = req->pick_current;
  current_pick_total_    = req->pick_total;

  int qty = std::max(1, req->quantity);
  RCLCPP_INFO(get_logger(), "=== PICK ORDER: %dx %s ===",
              qty, req->sku.empty() ? "(no sku)" : req->sku.c_str());

  try {
    auto [ok, msg] = pickLoop(qty,
      req->expected_width, req->expected_length,
      req->tolerance_pct, req->units, req->autobagger_mode);
    resp->success = ok;
    resp->message = msg;
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Pick loop exception: %s", e.what());
    resp->success = false;
    resp->message = e.what();
  }

  busy_ = false;
  setState(STATE_IDLE);
  setAndon(true, false, false);
}

std::pair<bool, std::string>
PickerNode::pickLoop(int quantity, float expected_width, float expected_length,
                     float tolerance_pct, const std::string & units, bool autobagger_mode)
{
  std::string pick_origin = "home";
  int consecutive_fails = 0;
  int i = 0;

  while (i < quantity) {
    if (abort_flag_.load()) return {false, "reset during pick"};

    // Re-arm the mid-transit suction watcher for this iteration. The grip
    // callback will only re-latch once per pick — a stale latch from a
    // previous iteration would otherwise drag a phantom drop_pose forward.
    transit_grip_lost_ = false;
    grip_lost_consec_count_ = 0;

    RCLCPP_INFO(get_logger(), "--- Pick %d/%d ---", i + 1, quantity);
    setAndon(true, false, false);

    // Block on autobagger fault before doing anything else this iteration.
    // Same flow as BIN_EMPTY: reportError() suspends until operator hits
    // Fixed/Abort. Only relevant when we're picking into the bagger.
    if (autobagger_mode && autobag_error_.load()) {
      RCLCPP_WARN(get_logger(), "Autobagger reports error — pausing pick");
      Json::Value ctx; ctx["message"] = "Autobagger fault — clear at machine, then click Fixed";
      Json::StreamWriterBuilder wb;
      auto action = reportError("AUTOBAGGER", Json::writeString(wb, ctx));
      if (action == "abort") return {false, "Aborted after AUTOBAGGER at pick " + std::to_string(i + 1)};
      continue;   // re-check at top of loop in case fault wasn't actually cleared
    }

    if (require_bin_present_) {
      setState(STATE_WAITING_BIN);
      RCLCPP_INFO(get_logger(), "Waiting for bin...");
      auto deadline = std::chrono::steady_clock::now() +
        std::chrono::duration_cast<std::chrono::milliseconds>(
          std::chrono::duration<double>(bin_present_timeout_sec_));
      while (!bin_present_.load()) {
        if (abort_flag_.load()) return {false, "reset during bin wait"};
        if (std::chrono::steady_clock::now() > deadline) return {false, "bin_present timeout"};
        std::this_thread::sleep_for(200ms);
      }
    }

    // Detect
    setState(STATE_DETECTING);
    auto bp = callBestPick(expected_width, expected_length, tolerance_pct, units);
    if (!bp.success) {
      RCLCPP_WARN(get_logger(), "Detection failed: %s", bp.message.c_str());
      Json::Value ctx; ctx["message"] = bp.message;
      Json::StreamWriterBuilder wb;
      auto action = reportError("BIN_EMPTY", Json::writeString(wb, ctx));
      if (action == "abort") {
        abortCleanup();
        return {false, "Aborted after BIN_EMPTY at pick " + std::to_string(i + 1)};
      }
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      continue;
    }

    double x = bp.detection.base_x + pick_offset_x_;
    double y = bp.detection.base_y + pick_offset_y_;
    double z = bp.detection.base_z + pick_offset_z_;

    if (!(ws_x_min_ <= x && x <= ws_x_max_ &&
          ws_y_min_ <= y && y <= ws_y_max_ &&
          ws_floor_ <= z && z <= ws_ceiling_)) {
      RCLCPP_WARN(get_logger(), "Target (%.3f,%.3f,%.3f) out of bounds", x, y, z);
      ++picks_failed_;
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      continue;
    }

    RCLCPP_INFO(get_logger(), "Target: (%.3f, %.3f, %.3f) class=%s",
                x, y, z, bp.detection.class_id.c_str());

    // Pick
    setState(STATE_PICKING);
    std::pair<bool, std::string> mv;
    if (pick_origin == "home") {
      mv = callMove("/robot_arm_move_from_home_to_bin_pick", x, y, z);
    } else {
      mv = callMove("/robot_arm_move_from_tote_thru_home_to_pick_from_bin", x, y, z);
    }
    if (!mv.first) {
      RCLCPP_ERROR(get_logger(), "Pick move failed: %s", mv.second.c_str());
      ++picks_failed_;
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      pick_origin = "home";
      continue;
    }

    // Grip check at bin
    std::this_thread::sleep_for(std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(grip_check_delay_sec_)));
    if (!checkGrip()) {
      callTrigger("/robot_arm_move_from_bin_to_home_position");
      Json::Value ctx;
      ctx["stage"]        = "at_bin";
      ctx["class_id"]     = bp.detection.class_id;
      ctx["grip_quality"] = grip_quality_.load();
      Json::StreamWriterBuilder wb;
      auto action = reportError("DROP", Json::writeString(wb, ctx));
      if (action == "abort") return {false, "Aborted after DROP at pick " + std::to_string(i + 1)};
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      pick_origin = "home";
      continue;
    }

    // Transport
    setState(STATE_TRANSPORTING);
    mv = callMove("/robot_arm_move_from_bin_thru_home_to_tote", x, y, z);
    if (!mv.first) {
      RCLCPP_ERROR(get_logger(), "Transport failed: %s", mv.second.c_str());
      ++picks_failed_;
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      pick_origin = "home";
      continue;
    }

    // Post-transit DROP detection. Two ways we can know we lost the item:
    //   (a) the mid-transit watcher latched a pose during PICKING/TRANSPORTING
    //       — drive the arm to that captured pose so the operator can see
    //       where the item dropped, then report. Pose goes into context_json.
    //   (b) watcher didn't latch (e.g. NO_GRIP samples didn't survive the
    //       debounce window, or grip flickered to GOOD before reaching the
    //       confirm count) but the sensor reads NO_GRIP at the chute now
    //       — report without a pose, current-pose fallback.
    const bool watcher_latched   = transit_grip_lost_.load();
    const bool sensor_no_grip    = !checkGrip();
    if (watcher_latched || sensor_no_grip) {
      Json::Value ctx;
      ctx["stage"]        = "in_transit";
      ctx["class_id"]     = bp.detection.class_id;
      ctx["grip_quality"] = grip_quality_.load();

      if (watcher_latched) {
        double dx, dy, dz;
        {
          std::lock_guard<std::mutex> lk(drop_pose_mu_);
          dx = drop_pose_x_;
          dy = drop_pose_y_;
          dz = drop_pose_z_;
        }
        setState(STATE_INDICATING_DROP_LOCATION);
        RCLCPP_WARN(get_logger(),
          "Driving to captured drop pose (%.3f, %.3f, %.3f) for operator visual reference",
          dx, dy, dz);
        auto im = callMove("/robot_arm_move_to_indicate_drop", dx, dy, dz);
        if (!im.first) {
          RCLCPP_WARN(get_logger(),
            "Indicate-drop move failed: %s — reporting error from current pose",
            im.second.c_str());
        }
        Json::Value pose(Json::arrayValue);
        pose.append(dx); pose.append(dy); pose.append(dz);
        ctx["drop_pose"] = pose;
      }

      Json::StreamWriterBuilder wb;
      auto action = reportError("DROP", Json::writeString(wb, ctx));
      if (action == "abort") {
        abortCleanup();
        return {false, "Aborted after DROP in transit at pick " + std::to_string(i + 1)};
      }
      if (action == "bagged") {
        // Operator placed the dropped item directly into the autobagger by
        // hand. Drive home from the indicate-drop pose, mark the pick
        // complete, and fire the last-item bagger cycle if needed — then
        // advance to the next pick.
        sendResetToHomeScript();
        pick_origin = "home";
        bool is_last = (i == quantity - 1);
        if (is_last && autobagger_mode) {
          setState(STATE_BAGGING);
          auto t = callTrigger("/robot_arm_cycle_autobagger", 60.0);
          if (!t.first) {
            Json::Value ac; ac["message"] = t.second;
            Json::StreamWriterBuilder wb2;
            auto a2 = reportError("AUTOBAGGER", Json::writeString(wb2, ac));
            if (a2 == "abort") return {false, "Aborted after AUTOBAGGER error"};
          }
        }
        ++picks_completed_;
        consecutive_fails = 0;
        ++i;
        RCLCPP_INFO(get_logger(), "=== PICK %d/%d OK (BAGGED by operator) ===",
                    picks_completed_.load(), quantity);
        continue;
      }
      if (max_consecutive_fails_ > 0 && ++consecutive_fails >= max_consecutive_fails_)
        return {false, "Stopped: " + std::to_string(consecutive_fails) + " consecutive failures"};
      pick_origin = "tote";
      continue;
    }

    // Drop. The /robot_arm_drop_item URScript releases vacuum and then
    // watches the drop-detector beam (DI 7) for a HIGH→LOW→HIGH pulse,
    // writing the verdict to an RTDE register that system_monitor relays
    // onto /drop_verified. We give the topic a brief settle window after
    // the service returns, then read the cached value.
    setState(STATE_DROPPING);
    callTrigger("/robot_arm_drop_item", 30.0);
    // Wait one system_monitor poll cycle (default 100ms @ 10Hz) so the
    // post-URScript register read has been published.
    std::this_thread::sleep_for(150ms);
    if (!drop_verified_.load()) {
      RCLCPP_WARN(get_logger(),
        "Drop not verified — beam-break HIGH→LOW→HIGH not seen within window");
      Json::Value ctx;
      ctx["stage"]    = "after_drop";
      ctx["class_id"] = bp.detection.class_id;
      Json::StreamWriterBuilder wb;
      // NOT "DROP" — that code means "item fell off mid-flight" (grip loss).
      // This is the opposite: vacuum released, no beam-break observed at the
      // chute, so the item never reached the tote. Distinct error_code so the
      // operator can tell the two situations apart.
      auto action = reportError("NO_DROP_DETECTED", Json::writeString(wb, ctx));
      if (action == "abort") {
        abortCleanup();
        return {false, "Aborted after NO_DROP_DETECTED at pick " + std::to_string(i + 1)};
      }
      // "fixed" → operator placed the item into the autobagger by hand.
      // Fall through to the success path so we advance to the next pick
      // (or fire the last-item bagger cycle) instead of re-picking — the
      // item is no longer in the tote.
    }
    setState(STATE_DROP_SUCCESS);

    // Autobagger (last item only)
    bool is_last = (i == quantity - 1);
    if (is_last && autobagger_mode) {
      setState(STATE_BAGGING);
      auto t = callTrigger("/robot_arm_cycle_autobagger", 60.0);
      if (!t.first) {
        Json::Value ctx; ctx["message"] = t.second;
        Json::StreamWriterBuilder wb;
        auto action = reportError("AUTOBAGGER", Json::writeString(wb, ctx));
        if (action == "abort") return {false, "Aborted after AUTOBAGGER error"};
        // 'fixed' → bagger is clear, continue
      }
    }

    ++picks_completed_;
    consecutive_fails = 0;
    pick_origin = "tote";
    ++i;
    RCLCPP_INFO(get_logger(), "=== PICK %d/%d OK ===", picks_completed_.load(), quantity);
  }

  if (pick_origin == "tote") {
    callTrigger("/robot_arm_move_from_tote_to_home_position");
  }
  setState(STATE_IDLE);
  return {true, "Completed " + std::to_string(picks_completed_.load()) + "/" + std::to_string(quantity) + " picks"};
}

// =====================================================================
// /picker/reset
// =====================================================================
void PickerNode::sendResetToHomeScript()
{
  // Reset path goes:  current -> safe_diag -> safe_high_bin_center -> home
  // safe_diag first lifts the arm clear over the tote regardless of starting
  // pose, then safe_bin_center, then home. Blends smooth the corners.
  std::ostringstream script;
  script << std::fixed << std::setprecision(3)
    << "def reset_to_home():\n"
    << "  set_digital_out(" << vacuum_pin_ << ", False)\n"
    << "  write_output_integer_register(" << moving_reg_ << ", 1)\n"
    << "  write_output_integer_register(" << in_bin_reg_ << ", 0)\n"
    << "  movel(p[" << safe_diag_x_ << ", " << safe_diag_y_ << ", " << safe_diag_z_ << ", "
    << ori_rx_ << ", " << ori_ry_ << ", " << ori_rz_ << "], a=0.3, v=0.2, r=0.1)\n"
    << "  movel(p[" << safe_bin_x_ << ", " << safe_bin_y_ << ", " << safe_bin_z_ << ", "
    << ori_rx_ << ", " << ori_ry_ << ", " << ori_rz_ << "], a=0.3, v=0.2, r=0.1)\n"
    << "  movel(p[" << home_x_ << ", " << home_y_ << ", " << home_z_ << ", "
    << ori_rx_ << ", " << ori_ry_ << ", " << ori_rz_ << "], a=0.5, v=0.3)\n"
    << "  write_output_integer_register(" << moving_reg_ << ", 0)\n"
    << "end\n"
    << "reset_to_home()\n";
  sendUrScript(script.str());

  std::this_thread::sleep_for(6s);  // matches Python — empirical "longer than motion"
}

void PickerNode::abortCleanup()
{
  // Operator chose Abort on a BIN_EMPTY or NO_DROP_DETECTED error. Before
  // returning failure to the api_node (and onward to the WMS), seal up
  // whatever the bagger holds and park the arm at home so the next order
  // starts from a known pose.
  RCLCPP_WARN(get_logger(), "=== ABORT CLEANUP: cycle bagger + home ===");
  setState(STATE_ABORTING);

  auto t = callTrigger("/robot_arm_cycle_autobagger", 60.0);
  if (!t.first) {
    RCLCPP_WARN(get_logger(),
      "abort cleanup: bagger cycle failed (%s) — continuing with home move",
      t.second.c_str());
  }

  try {
    sendResetToHomeScript();
  } catch (const std::exception & e) {
    RCLCPP_WARN(get_logger(), "abort cleanup: home move failed: %s", e.what());
  }
}

void PickerNode::resetCallback(
  const std::shared_ptr<std_srvs::srv::Trigger::Request> /*req*/,
  std::shared_ptr<std_srvs::srv::Trigger::Response> resp)
{
  RCLCPP_WARN(get_logger(), "=== RESET TO HOME ===");
  abort_flag_ = true;
  setState(STATE_RESETTING);

  sendResetToHomeScript();

  setState(STATE_IDLE);
  busy_ = false;
  abort_flag_ = false;
  setAndon(true, false, false);

  resp->success = true;
  resp->message = "Reset complete — robot at home";
  RCLCPP_INFO(get_logger(), "Reset complete");
}

// =====================================================================
// /picker/status
// =====================================================================
void PickerNode::statusCallback(
  const std::shared_ptr<std_srvs::srv::Trigger::Request> /*req*/,
  std::shared_ptr<std_srvs::srv::Trigger::Response> resp)
{
  int32_t s = getState();
  Json::Value root;
  root["state"]            = stateName(s);
  root["state_num"]        = s;
  root["busy"]             = busy_.load();
  root["picks_completed"]  = picks_completed_.load();
  root["picks_failed"]     = picks_failed_.load();
  root["bin_present"]      = bin_present_.load();
  root["robot_ready"]      = robot_ready_.load();
  root["robot_ok"]         = robot_ok_.load();
  root["grip_quality"]     = grip_quality_.load();
  Json::StreamWriterBuilder wb;
  resp->success = true;
  resp->message = Json::writeString(wb, root);
}

}  // namespace cypick_picker
