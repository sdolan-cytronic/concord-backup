// api_node (C++) — HTTP gateway between WMS / operator UI and the ROS pick stack.
// Faithful port of cypick.api_node (Python/Flask).
//
// Endpoints:
//   POST   /api/line_item                       — main entry; calls /pick (LineItem)
//   OPTIONS /api/line_item                      — CORS preflight
//   GET    /health                              — health/version
//   GET    /  +  /operator                      — serves operator HTML from disk
//   GET    /api/operator/status                 — cached state JSON
//   POST   /api/robot/lifecycle/<action>        — calls Trigger service on robot_server
//   GET    /api/events/pending                  — current operator-intervention prompt
//   GET    /api/events/recent?date=YYYY-MM-DD   — resolved events ring buffer
//   POST   /api/events/<event_id>/resolve       — operator Fixed/Abort, calls /picker/resolve_error
//   POST   /api/picker/reset                    — calls /picker/reset Trigger

#include "cypick_api_node/api_node.hpp"

#include <chrono>
#include <fstream>
#include <future>
#include <sstream>

#include <curl/curl.h>
#include <json/json.h>

// Proxies go through libcurl, not httplib — leave OpenSSL undefined so
// httplib.h compiles to its plain-HTTP server-only path.
#include <httplib.h>

using namespace std::chrono_literals;

namespace cypick_api_node
{

// =====================================================================
// Construction
// =====================================================================
ApiNode::ApiNode() : Node("api_node")
{
  flask_host_  = declare_parameter<std::string>("api_node.flask_host", "0.0.0.0");
  flask_port_  = declare_parameter<int>("api_node.flask_port", 5000);

  service_wait_timeout_           = declare_parameter<double>("api_node.service_wait_timeout", 2.0);
  service_call_timeout_           = declare_parameter<double>("api_node.service_call_timeout", 160.0);
  http_upstream_timeout_sec_      = declare_parameter<double>("api_node.http_upstream_timeout_sec", 5.0);
  http_form_resolve_timeout_sec_  = declare_parameter<double>("api_node.http_form_resolve_timeout_sec", 10.0);
  http_picker_reset_timeout_sec_  = declare_parameter<double>("api_node.http_picker_reset_timeout_sec", 30.0);

  upload_url_         = declare_parameter<std::string>("api_node.upload_url", "http://localhost:9091");
  operator_html_path_ = declare_parameter<std::string>(
    "api_node.operator_html_path", "/home/ros2/autobag/web/operator.html");

  // ---- subscribers (caching state) ----
  client_cb_group_ = create_callback_group(rclcpp::CallbackGroupType::Reentrant);

  robot_ready_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/robot_ready", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.robot_ready = m->data; });
  autobagger_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/autobagger_connected", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.autobagger_connected = m->data; });
  autobag_ready_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/autobag_ready", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.autobag_ready = m->data; });
  autobag_error_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/autobag_error", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.autobag_error = m->data; });
  robot_moving_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/robot_moving", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.robot_moving = m->data; });
  bin_present_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/bin_present", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.bin_present = m->data; });
  drop_detector_sub_ = create_subscription<std_msgs::msg::Bool>(
    "/drop_detector_connected", 10,
    [this](std_msgs::msg::Bool::SharedPtr m){ state_.drop_detector_connected = m->data; });

  robot_mode_sub_ = create_subscription<std_msgs::msg::String>(
    "/robot/mode", 10,
    [this](std_msgs::msg::String::SharedPtr m){
      std::lock_guard<std::mutex> lk(state_.strs_mu); state_.robot_mode = m->data; });
  safety_status_sub_ = create_subscription<std_msgs::msg::String>(
    "/robot/safety_status", 10,
    [this](std_msgs::msg::String::SharedPtr m){
      std::lock_guard<std::mutex> lk(state_.strs_mu); state_.robot_safety_status = m->data; });
  program_state_sub_ = create_subscription<std_msgs::msg::String>(
    "/robot/program_state", 10,
    [this](std_msgs::msg::String::SharedPtr m){
      std::lock_guard<std::mutex> lk(state_.strs_mu); state_.robot_program_state = m->data; });
  // /picker/state is latched (transient_local) by the picker.
  rclcpp::QoS picker_state_qos(rclcpp::KeepLast(1));
  picker_state_qos.transient_local().reliable();
  picker_state_full_sub_ = create_subscription<cypick_msgs::msg::PickerState>(
    "/picker/state", picker_state_qos,
    [this](cypick_msgs::msg::PickerState::SharedPtr m){
      {
        std::lock_guard<std::mutex> lk(state_.strs_mu);
        state_.picker_state = m->state;
      }
      onPickerState(m);
    });

  // ---- persistent /pick + /picker/resolve_error clients ----
  pick_client_ = create_client<cypick_msgs::srv::LineItem>(
    "/pick", rmw_qos_profile_services_default, client_cb_group_);
  resolve_error_client_ = create_client<cypick_msgs::srv::ResolveError>(
    "/picker/resolve_error", rmw_qos_profile_services_default, client_cb_group_);

  // ---- HTTP ----
  curl_global_init(CURL_GLOBAL_DEFAULT);
  http_ = std::make_unique<httplib::Server>();
  setupRoutes();

  RCLCPP_INFO(get_logger(), "api_node initialized — HTTP on %s:%d",
              flask_host_.c_str(), flask_port_);
}

ApiNode::~ApiNode() { if (http_) http_->stop(); }

// =====================================================================
// Lifecycle
// =====================================================================
void ApiNode::serveForever()
{
  RCLCPP_INFO(get_logger(), "Starting HTTP server on %s:%d",
              flask_host_.c_str(), flask_port_);
  http_->listen(flask_host_, flask_port_);
}

// =====================================================================
// Tiny helpers
// =====================================================================
namespace {
size_t curlWrite(void * ptr, size_t sz, size_t nm, void * ud) {
  auto * out = static_cast<std::string *>(ud);
  out->append(static_cast<char *>(ptr), sz * nm);
  return sz * nm;
}
std::string jsonReply(const Json::Value & v) {
  Json::StreamWriterBuilder b; b["indentation"] = "";
  return Json::writeString(b, v);
}
Json::Value parseJson(const std::string & body) {
  Json::Value v;
  Json::CharReaderBuilder rb;
  std::string err;
  std::unique_ptr<Json::CharReader> r(rb.newCharReader());
  r->parse(body.data(), body.data() + body.size(), &v, &err);
  return v;
}
void addCors(httplib::Response & res) {
  res.set_header("Access-Control-Allow-Origin", "*");
  res.set_header("Access-Control-Allow-Methods", "POST, GET, OPTIONS");
  res.set_header("Access-Control-Allow-Headers", "Content-Type, Authorization");
}
}  // namespace

// =====================================================================
// Route registration
// =====================================================================
void ApiNode::setupRoutes()
{
  // Global CORS via post_routing_handler.
  http_->set_post_routing_handler([](const httplib::Request &, httplib::Response & res){
    addCors(res);
  });

  // OPTIONS preflight
  http_->Options("/api/line_item",
    [](const httplib::Request &, httplib::Response & res){ res.status = 204; });
  http_->Options(R"(.*)",
    [](const httplib::Request &, httplib::Response & res){ res.status = 204; });

  // POST /api/line_item — main entry
  http_->Post("/api/line_item",
    [this](const httplib::Request & req, httplib::Response & res){
      int status = 200;
      auto body = handleLineItem(req.body, status);
      res.status = status;
      res.set_content(body, "application/json");
    });

  // GET /health
  http_->Get("/health",
    [](const httplib::Request &, httplib::Response & res){
      Json::Value v;
      v["status"] = "healthy";
      v["service"] = "api_bridge";
      v["build_string"] = "cypick_api_node (C++)";
      res.set_content(jsonReply(v), "application/json");
    });

  // GET / and /operator — serve HTML
  auto serve_html = [this](const httplib::Request &, httplib::Response & res){
    if (operator_html_path_.empty()) {
      res.status = 500;
      res.set_content("operator.html path not configured", "text/plain");
      return;
    }
    std::ifstream f(operator_html_path_, std::ios::binary);
    if (!f) {
      res.status = 500;
      res.set_content("operator.html not found at " + operator_html_path_,
                      "text/plain");
      return;
    }
    std::ostringstream os; os << f.rdbuf();
    res.set_content(os.str(), "text/html");
  };
  http_->Get("/", serve_html);
  http_->Get("/operator", serve_html);

  // GET /api/operator/status
  http_->Get("/api/operator/status",
    [this](const httplib::Request &, httplib::Response & res){
      res.set_content(handleOperatorStatus(), "application/json");
    });

  // POST /api/robot/lifecycle/<action>
  http_->Post(R"(/api/robot/lifecycle/([\w_-]+))",
    [this](const httplib::Request & req, httplib::Response & res){
      auto action = req.matches[1];
      int status = 200;
      auto body = handleLifecycle(action, status);
      res.status = status;
      res.set_content(body, "application/json");
    });

  http_->Post("/api/picker/reset",
    [this](const httplib::Request & /*req*/, httplib::Response & res){
      auto [ok, msg] = callTrigger("/picker/reset",
                                   service_wait_timeout_,
                                   http_picker_reset_timeout_sec_);
      Json::Value v;
      v["success"] = ok;
      if (!msg.empty()) v["message"] = msg;
      res.status = ok ? 200 : 503;
      res.set_content(jsonReply(v), "application/json");
    });

  // GET /api/events/pending  → current operator-intervention prompt (or empty)
  http_->Get("/api/events/pending",
    [this](const httplib::Request & /*req*/, httplib::Response & res){
      res.set_content(handleEventsPending(), "application/json");
    });

  // GET /api/events/recent?date=YYYY-MM-DD  → resolved events from ring buffer
  http_->Get("/api/events/recent",
    [this](const httplib::Request & req, httplib::Response & res){
      std::string d = req.has_param("date") ? req.get_param_value("date") : "";
      res.set_content(handleEventsRecent(d), "application/json");
    });

  // POST /api/events/<event_id>/resolve  → operator clicked Fixed or Abort
  http_->Post(R"(/api/events/([^/]+)/resolve)",
    [this](const httplib::Request & req, httplib::Response & res){
      std::string event_id{req.matches[1]};
      int status = 200;
      auto body = handleEventsResolve(event_id, req.body, status);
      res.status = status;
      res.set_content(body, "application/json");
    });
}

// =====================================================================
// /api/line_item — calls /pick (LineItem)
// =====================================================================
std::string ApiNode::handleLineItem(const std::string & json_body, int & status)
{
  RCLCPP_INFO(get_logger(), "----------------------------------------------------------");
  RCLCPP_INFO(get_logger(), "Received line item request via REST API from WMS");

  Json::Value data = parseJson(json_body);
  if (data.isNull() || !data.isObject()) {
    status = 400;
    Json::Value v; v["success"] = false; v["message"] = "No JSON data received";
    return jsonReply(v);
  }

  // Pre-flight
  if (!state_.robot_ready.load()) {
    status = 503;
    Json::Value v; v["success"] = false; v["message"] = "No robot connected";
    RCLCPP_WARN(get_logger(), "REJECTED: robot not ready");
    return jsonReply(v);
  }

  std::string zpl = data.get("zpl_data_base64", "").asString();
  int pick_current = data.get("pick_current", 1).asInt();
  int pick_total   = data.get("pick_total", 1).asInt();

  if (!zpl.empty()) {
    if (!state_.autobagger_connected.load()) {
      status = 503;
      Json::Value v; v["success"] = false;
      v["message"] = "Autobagger not connected, no ZPL label sent";
      RCLCPP_WARN(get_logger(), "REJECTED: autobagger not connected, ZPL label not sent");
      return jsonReply(v);
    }
    state_.autobagger_mode_on = true;
  } else if (pick_current != pick_total) {
    state_.autobagger_mode_on = false;
    RCLCPP_INFO(get_logger(),
      "No ZPL and pick %d/%d, autobagger_mode_on -> false",
      pick_current, pick_total);
  }

  if (!data.isMember("sku")) {
    status = 400;
    Json::Value v; v["success"] = false; v["message"] = "Missing required field: sku";
    return jsonReply(v);
  }
  if (!data.isMember("quantity")) {
    status = 400;
    Json::Value v; v["success"] = false; v["message"] = "Missing required field: quantity";
    return jsonReply(v);
  }

  // Build LineItem.Request
  auto req = std::make_shared<cypick_msgs::srv::LineItem::Request>();
  req->sku = data["sku"].asString();
  req->quantity = data["quantity"].asInt();
  req->pick_current = pick_current;
  req->pick_total = pick_total;
  req->expected_width  = data.get("width", 0.0).asFloat();
  req->expected_length = data.get("length", 0.0).asFloat();
  req->zpl_data_base64 = zpl;
  req->autobagger_mode = state_.autobagger_mode_on.load();

  std::string units = data.get("dimensional_units", data.get("units", "").asString()).asString();
  for (auto & c : units) c = static_cast<char>(std::tolower(c));
  if (units == "mm" || units == "in" || units == "m") req->units = units;

  if (data.isMember("tolerance_pct") && !data["tolerance_pct"].isNull()) {
    float tol = data["tolerance_pct"].asFloat();
    if (tol > 0.0f) req->tolerance_pct = tol;
  }

  RCLCPP_INFO(get_logger(),
    "Calling ROS2 /pick: SKU=%s, Qty=%d, Pick %d/%d, w=%.3f, l=%.3f",
    req->sku.c_str(), req->quantity, req->pick_current, req->pick_total,
    req->expected_width, req->expected_length);

  {
    std::lock_guard<std::mutex> lk(state_.strs_mu);
    state_.current_sku          = req->sku;
    state_.current_pick_current = req->pick_current;
    state_.current_pick_total   = req->pick_total;
  }

  auto result = callLineItem(req);

  {
    std::lock_guard<std::mutex> lk(state_.strs_mu);
    state_.current_sku.clear();
    state_.current_pick_current = 0;
    state_.current_pick_total   = 0;
  }

  if (!result) {
    status = 500;
    Json::Value v; v["success"] = false; v["message"] = "Service call failed or timed out";
    return jsonReply(v);
  }

  if (pick_current == pick_total) {
    state_.autobagger_mode_on = false;
    RCLCPP_INFO(get_logger(),
      "End of order (pick %d/%d), autobagger_mode_on reset to false",
      pick_current, pick_total);
  }
  Json::Value v;
  v["success"] = result->success;
  v["message"] = result->message;
  return jsonReply(v);
}

// =====================================================================
// Operator status JSON
// =====================================================================
std::string ApiNode::handleOperatorStatus()
{
  std::string mode, safety, program, picker, sku;
  int32_t pick_current = 0, pick_total = 0;
  {
    std::lock_guard<std::mutex> lk(state_.strs_mu);
    mode         = state_.robot_mode;
    safety       = state_.robot_safety_status;
    program      = state_.robot_program_state;
    picker       = state_.picker_state;
    sku          = state_.current_sku;
    pick_current = state_.current_pick_current;
    pick_total   = state_.current_pick_total;
  }
  Json::Value v;
  if (mode.empty())    v["mode"]    = Json::Value();    else v["mode"]    = mode;
  if (safety.empty())  v["safety"]  = Json::Value();    else v["safety"]  = safety;
  if (program.empty()) v["program"] = Json::Value();    else v["program"] = program;
  if (picker.empty())  v["picker_state"] = Json::Value(); else v["picker_state"] = picker;
  if (sku.empty())     v["sku"]     = Json::Value();    else v["sku"]     = sku;
  v["pick_current"]            = pick_current;
  v["pick_total"]              = pick_total;
  v["robot_ready"]             = state_.robot_ready.load();
  v["robot_moving"]            = state_.robot_moving.load();
  v["bin_present"]             = state_.bin_present.load();
  v["autobagger_connected"]    = state_.autobagger_connected.load();
  v["autobag_ready"]           = state_.autobag_ready.load();
  v["autobag_error"]           = state_.autobag_error.load();
  v["drop_detector_connected"] = state_.drop_detector_connected.load();
  return jsonReply(v);
}

// =====================================================================
// Lifecycle (cold_start / power_off / unlock_protective_stop)
// =====================================================================
std::string ApiNode::handleLifecycle(const std::string & action, int & status)
{
  static const std::unordered_map<std::string, std::string> kActions = {
    {"cold_start",             "/robot/cold_start"},
    {"power_off",              "/robot/power_off"},
    {"unlock_protective_stop", "/robot/unlock_protective_stop"},
  };
  auto it = kActions.find(action);
  if (it == kActions.end()) {
    status = 404;
    Json::Value v; v["success"] = false; v["message"] = "unknown action: " + action;
    return jsonReply(v);
  }
  // cold_start chains 4 dashboard stages → 40s budget; others fast.
  double call_timeout = (action == "cold_start") ? 40.0 : 10.0;
  auto [ok, msg] = callTrigger(it->second, service_wait_timeout_, call_timeout);
  RCLCPP_INFO(get_logger(),
    "lifecycle /%s -> ok=%s, msg=\"%s\"",
    action.c_str(), ok ? "true" : "false", msg.c_str());
  Json::Value v; v["success"] = ok; v["message"] = msg;
  return jsonReply(v);
}

// =====================================================================
// HTTP proxy helpers (libcurl)
// =====================================================================
std::string ApiNode::httpGetProxy(const std::string & url, const std::string & query, int & status)
{
  CURL * c = curl_easy_init();
  if (!c) { status = 502; return R"({"success":false,"error":"curl_init failed"})"; }
  std::string full = url;
  if (!query.empty()) full += (full.find('?') == std::string::npos ? '?' : '&') + query;

  std::string response;
  curl_easy_setopt(c, CURLOPT_URL, full.c_str());
  curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, curlWrite);
  curl_easy_setopt(c, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(c, CURLOPT_TIMEOUT, static_cast<long>(http_upstream_timeout_sec_));

  CURLcode rc = curl_easy_perform(c);
  long http = 0;
  curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &http);
  curl_easy_cleanup(c);

  if (rc != CURLE_OK) {
    status = 502;
    Json::Value v; v["success"] = false; v["error"] = curl_easy_strerror(rc);
    return jsonReply(v);
  }
  status = static_cast<int>(http);
  return response;
}

std::string ApiNode::httpPostProxy(const std::string & url, const std::string & body,
                                   double timeout, int & status)
{
  CURL * c = curl_easy_init();
  if (!c) { status = 502; return R"({"success":false,"error":"curl_init failed"})"; }
  struct curl_slist * headers = nullptr;
  headers = curl_slist_append(headers, "Content-Type: application/json");

  std::string response;
  curl_easy_setopt(c, CURLOPT_URL, url.c_str());
  curl_easy_setopt(c, CURLOPT_POST, 1L);
  curl_easy_setopt(c, CURLOPT_POSTFIELDS, body.c_str());
  curl_easy_setopt(c, CURLOPT_POSTFIELDSIZE, static_cast<long>(body.size()));
  curl_easy_setopt(c, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(c, CURLOPT_WRITEFUNCTION, curlWrite);
  curl_easy_setopt(c, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(c, CURLOPT_TIMEOUT, static_cast<long>(timeout));

  CURLcode rc = curl_easy_perform(c);
  long http = 0;
  curl_easy_getinfo(c, CURLINFO_RESPONSE_CODE, &http);
  curl_slist_free_all(headers);
  curl_easy_cleanup(c);

  if (rc != CURLE_OK) {
    status = 502;
    Json::Value v; v["success"] = false; v["error"] = curl_easy_strerror(rc);
    return jsonReply(v);
  }
  status = static_cast<int>(http);
  return response;
}

// =====================================================================
// ROS service helpers (called from HTTP threads — executor on its own thread
// dispatches the future completion).
// =====================================================================
std::pair<bool, std::string>
ApiNode::callTrigger(const std::string & svc, double wait_timeout, double call_timeout)
{
  auto client = create_client<std_srvs::srv::Trigger>(
    svc, rmw_qos_profile_services_default, client_cb_group_);

  auto wait_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::duration<double>(wait_timeout));
  if (!client->wait_for_service(wait_ns)) {
    return {false, "service " + svc + " not available"};
  }

  auto future = client->async_send_request(std::make_shared<std_srvs::srv::Trigger::Request>());
  auto deadline = std::chrono::steady_clock::now() +
    std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(call_timeout));
  while (future.wait_for(50ms) == std::future_status::timeout) {
    if (!rclcpp::ok()) return {false, "shutdown"};
    if (std::chrono::steady_clock::now() > deadline) {
      return {false, "service " + svc + " timed out"};
    }
  }
  auto resp = future.get();
  return {resp->success, resp->message};
}

cypick_msgs::srv::LineItem::Response::SharedPtr
ApiNode::callLineItem(const cypick_msgs::srv::LineItem::Request::SharedPtr & req)
{
  auto wait_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::duration<double>(service_wait_timeout_));
  if (!pick_client_->wait_for_service(wait_ns)) {
    RCLCPP_ERROR(get_logger(), "ROS2 /pick service not available");
    return nullptr;
  }
  auto future = pick_client_->async_send_request(req);
  auto deadline = std::chrono::steady_clock::now() +
    std::chrono::duration_cast<std::chrono::milliseconds>(
      std::chrono::duration<double>(service_call_timeout_));
  while (future.wait_for(50ms) == std::future_status::timeout) {
    if (!rclcpp::ok()) return nullptr;
    if (std::chrono::steady_clock::now() > deadline) {
      RCLCPP_ERROR(get_logger(), "Service call timed out");
      return nullptr;
    }
  }
  auto resp = future.get();
  RCLCPP_INFO(get_logger(),
    "Service response: success=%s, message=\"%s\"",
    resp->success ? "true" : "false", resp->message.c_str());
  return resp;
}

// =====================================================================
// /picker/state subscription → mirror picker's pending-error state.
// Picker is authoritative; api_node only reflects what picker publishes.
// =====================================================================
void ApiNode::onPickerState(const cypick_msgs::msg::PickerState::SharedPtr m)
{
  std::lock_guard<std::mutex> lk(events_mu_);
  const bool is_error = !m->event_id.empty();

  if (is_error) {
    // ERROR_<code>: extract just the code (e.g. "ERROR_BIN_EMPTY" → "BIN_EMPTY").
    std::string code = m->state;
    if (code.rfind("ERROR_", 0) == 0) code = code.substr(6);

    if (!pending_event_ || pending_event_->event_id != m->event_id) {
      // New error (or replacing a stale one we somehow missed).
      PendingEvent ev;
      ev.event_id     = m->event_id;
      ev.error_code   = code;
      ev.pick_number  = m->pick_number;
      ev.machine_id   = m->machine_id;
      ev.context_json = m->context_json.empty() ? "{}" : m->context_json;
      ev.received_at  = now();
      pending_event_  = ev;
      RCLCPP_WARN(get_logger(),
        "Operator intervention pending: %s [%s] pick=%d",
        code.c_str(), m->event_id.c_str(), m->pick_number);
    }
    return;
  }

  // Non-error state. If we had a pending event, it just got resolved by picker.
  // We don't know the action here (picker doesn't echo it), so infer from state:
  //   ABORTED → "abort", anything else → "fixed".
  if (pending_event_) {
    ResolvedEvent re;
    re.event = *pending_event_;
    re.resolved_action = (m->state == "ABORTED") ? "abort" : "fixed";
    re.resolved_at = now();
    re.resolution_sec = (re.resolved_at - re.event.received_at).seconds();
    recent_events_.push_back(std::move(re));
    while (recent_events_.size() > RECENT_EVENTS_MAX) recent_events_.pop_front();
    pending_event_.reset();
  }
}

// =====================================================================
// /api/events handlers
// =====================================================================
namespace {
Json::Value eventToJson(const ApiNode::PendingEvent & e, double elapsed_sec)
{
  Json::Value v;
  v["event_id"]     = e.event_id;
  v["error_code"]   = e.error_code;
  v["pick_number"]  = e.pick_number;
  v["machine_id"]   = e.machine_id;
  v["elapsed_sec"]  = elapsed_sec;
  Json::CharReaderBuilder rb;
  std::unique_ptr<Json::CharReader> reader(rb.newCharReader());
  Json::Value ctx;
  std::string err;
  if (e.context_json.empty() ||
      !reader->parse(e.context_json.data(),
                     e.context_json.data() + e.context_json.size(), &ctx, &err)) {
    ctx = Json::objectValue;
  }
  v["context"] = ctx;
  return v;
}
}  // anonymous namespace

std::string ApiNode::handleEventsPending()
{
  Json::Value v;
  v["success"] = true;
  Json::Value arr(Json::arrayValue);
  std::lock_guard<std::mutex> lk(events_mu_);
  if (pending_event_) {
    double elapsed = (now() - pending_event_->received_at).seconds();
    arr.append(eventToJson(*pending_event_, elapsed));
  }
  v["events"] = arr;
  return jsonReply(v);
}

std::string ApiNode::handleEventsRecent(const std::string & date_filter)
{
  Json::Value v;
  v["success"] = true;
  Json::Value arr(Json::arrayValue);
  std::lock_guard<std::mutex> lk(events_mu_);
  for (const auto & re : recent_events_) {
    // ISO date prefix from rclcpp::Time epoch seconds (UTC).
    std::time_t t = static_cast<std::time_t>(re.resolved_at.seconds());
    std::tm tm{}; gmtime_r(&t, &tm);
    char buf[16]; std::strftime(buf, sizeof(buf), "%Y-%m-%d", &tm);
    if (!date_filter.empty() && date_filter != buf) continue;
    Json::Value ev = eventToJson(re.event, re.resolution_sec);
    char tbuf[32]; std::strftime(tbuf, sizeof(tbuf), "%Y-%m-%dT%H:%M:%SZ", &tm);
    ev["timestamp"]      = tbuf;
    ev["action"]         = re.resolved_action;
    ev["resolution_sec"] = re.resolution_sec;
    arr.append(ev);
  }
  v["events"] = arr;
  return jsonReply(v);
}

std::string ApiNode::handleEventsResolve(const std::string & event_id,
                                         const std::string & json_body,
                                         int & status)
{
  // Validate body
  Json::Value body = parseJson(json_body);
  std::string action = body.isObject() ? body.get("action", "").asString() : "";
  if (action != "fixed" && action != "abort" && action != "bagged") {
    status = 400;
    Json::Value v; v["success"] = false; v["message"] = "action must be 'fixed', 'bagged', or 'abort'";
    return jsonReply(v);
  }

  // Validate against current pending event
  {
    std::lock_guard<std::mutex> lk(events_mu_);
    if (!pending_event_) {
      status = 404;
      Json::Value v; v["success"] = false; v["message"] = "no pending event";
      return jsonReply(v);
    }
    if (pending_event_->event_id != event_id) {
      status = 404;
      Json::Value v; v["success"] = false; v["message"] = "event_id does not match pending";
      return jsonReply(v);
    }
  }

  // Call /picker/resolve_error
  using cypick_msgs::srv::ResolveError;
  if (!resolve_error_client_->wait_for_service(
        std::chrono::duration_cast<std::chrono::nanoseconds>(
          std::chrono::duration<double>(service_wait_timeout_)))) {
    status = 503;
    Json::Value v; v["success"] = false; v["message"] = "/picker/resolve_error not available";
    return jsonReply(v);
  }
  auto req = std::make_shared<ResolveError::Request>();
  req->event_id = event_id;
  req->action   = action;
  auto future = resolve_error_client_->async_send_request(req);
  auto deadline = std::chrono::steady_clock::now() +
                  std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::duration<double>(service_call_timeout_));
  while (rclcpp::ok() && std::chrono::steady_clock::now() < deadline) {
    if (future.wait_for(std::chrono::milliseconds(100)) == std::future_status::ready) break;
  }
  if (future.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready) {
    status = 504;
    Json::Value v; v["success"] = false; v["message"] = "resolve_error timed out";
    return jsonReply(v);
  }
  auto resp = future.get();
  Json::Value v;
  v["success"] = resp->success;
  v["message"] = resp->message;
  status = resp->success ? 200 : 409;
  return jsonReply(v);
}

}  // namespace cypick_api_node
