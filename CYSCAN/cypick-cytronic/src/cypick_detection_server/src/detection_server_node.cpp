// detection_server (C++) — RealSense RGB-D + Roboflow Inference Server +
// best-pick selection. Faithful port of cypick.detection_server_node (Python).
//
// Services:   /get_detections (DetectedObjects), /get_best_pick (BestPick)
// Publishes:  ~/observation (DetectionObservation), ~/best_pick_observation
// Subscribes: /camera/camera/color/image_raw, .../aligned_depth_to_color/image_raw,
//             /camera/camera/color/camera_info
//
// Inference target: `network.detection_api_url` (e.g. http://10.64.6.139:9001).
// Required — node refuses to start if unset (no public-cloud fallback).

#include "cypick_detection_server/detection_server_node.hpp"

#include <algorithm>
#include <cstring>
#include <sstream>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

#include <cv_bridge/cv_bridge.h>
#include <tf2_geometry_msgs/tf2_geometry_msgs.hpp>
#include <tf2/LinearMath/Matrix3x3.h>
#include <tf2/LinearMath/Quaternion.h>

#include <sensor_msgs/msg/point_cloud2.hpp>
#include <sensor_msgs/msg/point_field.hpp>
#include <sensor_msgs/point_cloud2_iterator.hpp>

#include <curl/curl.h>
#include <json/json.h>

namespace cypick_detection_server
{

namespace {

// --- libcurl write callback ---
size_t curlWrite(void * ptr, size_t size, size_t nmemb, void * userdata)
{
  auto * out = static_cast<std::string *>(userdata);
  out->append(static_cast<char *>(ptr), size * nmemb);
  return size * nmemb;
}

}  // namespace

DetectionServer::DetectionServer()
: Node("detection_server")
{
  // ---- declare detection params ----
  api_key_         = declare_parameter<std::string>("detection_server.api_key", "");
  api_url_         = declare_parameter<std::string>("network.detection_api_url", "");
  if (api_url_.empty()) {
    RCLCPP_FATAL(get_logger(),
      "network.detection_api_url is not set. Launch via cypick.launch.py "
      "or pass --ros-args --params-file. No public-cloud fallback.");
    throw std::runtime_error("detection_api_url unset");
  }

  workspace_       = declare_parameter<std::string>("detection_server.workspace", "");
  workflow_        = declare_parameter<std::string>("detection_server.workflow",  "");
  if (workspace_.empty() || workflow_.empty()) {
    RCLCPP_FATAL(get_logger(),
      "detection_server.workspace / detection_server.workflow not set. "
      "Configure them in system_config.yaml.");
    throw std::runtime_error("workspace/workflow unset");
  }
  confidence_      = declare_parameter<double>("detection_server.confidence", 0.8);
  iou_threshold_   = declare_parameter<double>("detection_server.iou_threshold", 0.5);
  max_detections_  = declare_parameter<int>("detection_server.max_detections", 10);

  roi_.x      = declare_parameter<int>("detection_server.roi_x", 250);
  roi_.y      = declare_parameter<int>("detection_server.roi_y", 4);
  roi_.width  = declare_parameter<int>("detection_server.roi_width", 900);
  roi_.height = declare_parameter<int>("detection_server.roi_height", 610);

  min_valid_depth_ = declare_parameter<double>("detection_server.min_valid_depth", 0.2);
  max_valid_depth_ = declare_parameter<double>("detection_server.max_valid_depth", 2.0);

  // ---- workspace / best-pick params ----
  cfg_.floor       = declare_parameter<double>("workspace.floor",       -0.204);
  cfg_.x_min_limit = declare_parameter<double>("workspace.x_min_limit", -0.273);
  cfg_.x_max_limit = declare_parameter<double>("workspace.x_max_limit",  0.269);
  cfg_.y_min_limit = declare_parameter<double>("workspace.y_min_limit",  0.424);
  cfg_.y_max_limit = declare_parameter<double>("workspace.y_max_limit",  0.742);
  cfg_.ceiling     = declare_parameter<double>("workspace.ceiling",      0.230);
  cfg_.end_effector_width =
                     declare_parameter<double>("robot_motion.end_effector_width", 0.050);

  sku_filter_ = declare_parameter<std::string>("best_pick.sku_filter", "");

  camera_optical_frame_ =
    declare_parameter<std::string>("frames.camera_frame", "camera_color_optical_frame");
  base_link_frame_ =
    declare_parameter<std::string>("frames.base_frame", "base_link");

  // ---- live param updates ----
  param_cb_handle_ = add_on_set_parameters_callback(
    std::bind(&DetectionServer::onParamsChanged, this, std::placeholders::_1));

  // ---- TF ----
  tf_buffer_ = std::make_shared<tf2_ros::Buffer>(get_clock());
  tf_listener_ = std::make_shared<tf2_ros::TransformListener>(*tf_buffer_);

  // ---- subscribers (BEST_EFFORT, depth=1) ----
  auto qos = rclcpp::QoS(rclcpp::KeepLast(1)).best_effort();
  color_sub_ = create_subscription<sensor_msgs::msg::Image>(
    "/camera/camera/color/image_raw", qos,
    std::bind(&DetectionServer::onColor, this, std::placeholders::_1));
  depth_sub_ = create_subscription<sensor_msgs::msg::Image>(
    "/camera/camera/aligned_depth_to_color/image_raw", qos,
    std::bind(&DetectionServer::onDepth, this, std::placeholders::_1));
  cam_info_sub_ = create_subscription<sensor_msgs::msg::CameraInfo>(
    "/camera/camera/color/camera_info", qos,
    std::bind(&DetectionServer::onCameraInfo, this, std::placeholders::_1));

  // ---- services ----
  det_srv_ = create_service<cypick_msgs::srv::DetectedObjects>(
    "get_detections",
    std::bind(&DetectionServer::detectionCallback, this,
              std::placeholders::_1, std::placeholders::_2));
  best_pick_srv_ = create_service<cypick_msgs::srv::BestPick>(
    "get_best_pick",
    std::bind(&DetectionServer::bestPickCallback, this,
              std::placeholders::_1, std::placeholders::_2));

  // ---- publishers ----
  obs_pub_ = create_publisher<cypick_msgs::msg::DetectionObservation>("~/observation", 10);
  best_pick_obs_pub_ = create_publisher<cypick_msgs::msg::BestPickObservation>(
    "~/best_pick_observation", 10);

  // ---- 2 Hz dashboard heartbeat ----
  heartbeat_timer_ = create_wall_timer(
    std::chrono::milliseconds(500),
    std::bind(&DetectionServer::heartbeat, this));

  // ---- libcurl global init (idempotent) ----
  curl_global_init(CURL_GLOBAL_DEFAULT);

  RCLCPP_INFO(get_logger(),
    "Detection + best-pick server initialized (workflow=%s/%s, api_url=%s)",
    workspace_.c_str(), workflow_.c_str(), api_url_.c_str());
}

// =====================================================================
// Subscribers
// =====================================================================
void DetectionServer::onColor(const sensor_msgs::msg::Image::SharedPtr msg)
{
  try {
    color_image_ = cv_bridge::toCvCopy(msg, "bgr8")->image;
    last_color_stamp_ = msg->header.stamp;
  } catch (const cv_bridge::Exception & e) {
    RCLCPP_WARN(get_logger(), "color cv_bridge failed: %s", e.what());
  }
}

void DetectionServer::onDepth(const sensor_msgs::msg::Image::SharedPtr msg)
{
  try {
    depth_image_ = cv_bridge::toCvCopy(msg)->image;
  } catch (const cv_bridge::Exception & e) {
    RCLCPP_WARN(get_logger(), "depth cv_bridge failed: %s", e.what());
  }
}

void DetectionServer::onCameraInfo(const sensor_msgs::msg::CameraInfo::SharedPtr msg)
{
  camera_info_ = msg;
}

// =====================================================================
// 2 Hz heartbeat — dashboard live image
// =====================================================================
void DetectionServer::heartbeat()
{
  if (color_image_.empty()) return;
  try {
    cypick_msgs::msg::DetectionObservation obs;
    obs.header.stamp = now();
    obs.header.frame_id = "base_link";
    auto img_msg = cv_bridge::CvImage(obs.header, "bgr8", color_image_).toImageMsg();
    obs.color_image = *img_msg;
    obs_pub_->publish(obs);
  } catch (...) {
    // best-effort; swallow failures
  }
}

// =====================================================================
// Live param updates
// =====================================================================
rcl_interfaces::msg::SetParametersResult
DetectionServer::onParamsChanged(const std::vector<rclcpp::Parameter> & params)
{
  rcl_interfaces::msg::SetParametersResult res;
  res.successful = true;
  for (const auto & p : params) {
    if (p.get_name() == "detection_server.confidence") {
      confidence_ = p.as_double();
      RCLCPP_INFO(get_logger(), "Live update: confidence -> %.3f", confidence_);
    } else if (p.get_name() == "detection_server.iou_threshold") {
      iou_threshold_ = p.as_double();
      RCLCPP_INFO(get_logger(), "Live update: iou_threshold -> %.3f", iou_threshold_);
    } else if (p.get_name() == "detection_server.max_detections") {
      max_detections_ = p.as_int();
      RCLCPP_INFO(get_logger(), "Live update: max_detections -> %d", max_detections_);
    } else if (p.get_name() == "best_pick.sku_filter") {
      sku_filter_ = p.as_string();
      RCLCPP_INFO(get_logger(), "Live update: sku_filter -> \"%s\"", sku_filter_.c_str());
    }
  }
  return res;
}

// =====================================================================
// Inference HTTP call (cypick_inference_server)
//   POST {api_url}/v1/workflows/{workspace}/{workflow}/infer
//   multipart/form-data, field "image" = JPEG bytes
//   header "auth: Bearer {api_key}"
//   response: [{"predictions": {"predictions": [{x,y,width,height,class,confidence}, ...]}}]
// =====================================================================
std::vector<Prediction> DetectionServer::runInference(const cv::Mat & bgr) const
{
  std::vector<uint8_t> jpeg;
  if (!cv::imencode(".jpg", bgr, jpeg)) {
    RCLCPP_ERROR(get_logger(), "cv::imencode failed");
    return {};
  }

  std::ostringstream url;
  url << api_url_;
  if (!api_url_.empty() && api_url_.back() != '/') url << '/';
  url << "v1/workflows/" << workspace_ << "/" << workflow_ << "/infer";

  CURL * curl = curl_easy_init();
  if (!curl) {
    RCLCPP_ERROR(get_logger(), "curl_easy_init failed");
    return {};
  }
  std::string response;
  struct curl_slist * headers = nullptr;
  std::string auth_hdr = "auth: Bearer " + api_key_;
  headers = curl_slist_append(headers, auth_hdr.c_str());

  curl_mime * mime = curl_mime_init(curl);
  curl_mimepart * part = curl_mime_addpart(mime);
  curl_mime_name(part, "image");
  curl_mime_filename(part, "frame.jpg");
  curl_mime_type(part, "image/jpeg");
  curl_mime_data(part, reinterpret_cast<const char *>(jpeg.data()), jpeg.size());

  curl_easy_setopt(curl, CURLOPT_URL, url.str().c_str());
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
  curl_easy_setopt(curl, CURLOPT_MIMEPOST, mime);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, curlWrite);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);

  CURLcode rc = curl_easy_perform(curl);
  long http_code = 0;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
  curl_mime_free(mime);
  curl_slist_free_all(headers);
  curl_easy_cleanup(curl);

  if (rc != CURLE_OK) {
    RCLCPP_ERROR(get_logger(), "curl error: %s", curl_easy_strerror(rc));
    return {};
  }
  if (http_code != 200) {
    RCLCPP_ERROR(get_logger(), "inference HTTP %ld: %s",
                 http_code, response.substr(0, 200).c_str());
    return {};
  }

  Json::CharReaderBuilder rb;
  std::string err;
  Json::Value root;
  std::unique_ptr<Json::CharReader> reader(rb.newCharReader());
  if (!reader->parse(response.data(), response.data() + response.size(), &root, &err)) {
    RCLCPP_ERROR(get_logger(), "JSON parse failed: %s", err.c_str());
    return {};
  }
  // Server wraps results: [ { "predictions": { "predictions": [...] } } ]
  const Json::Value & list = root.isArray() && !root.empty()
                               ? root[0]["predictions"]["predictions"]
                               : root["predictions"];
  std::vector<Prediction> preds;
  for (const auto & p : list) {
    Prediction pr;
    pr.x = p.get("x", 0).asDouble();
    pr.y = p.get("y", 0).asDouble();
    pr.width = p.get("width", 0).asDouble();
    pr.height = p.get("height", 0).asDouble();
    pr.confidence = p.get("confidence", 0).asDouble();
    pr.cls = p.get("class", "unknown").asString();
    preds.push_back(pr);
  }
  return preds;
}

// =====================================================================
// Class-agnostic NMS (mirror of Python implementation)
// =====================================================================
std::vector<Prediction>
DetectionServer::nonMaxSuppress(std::vector<Prediction> preds, double iou)
{
  if (preds.empty() || iou >= 1.0) return preds;
  std::sort(preds.begin(), preds.end(),
            [](const Prediction & a, const Prediction & b) {
              return a.confidence > b.confidence;
            });
  std::vector<Prediction> kept;
  for (const auto & p : preds) {
    double px0 = p.x - p.width / 2, py0 = p.y - p.height / 2;
    double px1 = p.x + p.width / 2, py1 = p.y + p.height / 2;
    double pa = std::max(0.0, (px1 - px0) * (py1 - py0));
    bool suppress = false;
    for (const auto & k : kept) {
      double kx0 = k.x - k.width / 2, ky0 = k.y - k.height / 2;
      double kx1 = k.x + k.width / 2, ky1 = k.y + k.height / 2;
      double ix0 = std::max(px0, kx0), iy0 = std::max(py0, ky0);
      double ix1 = std::min(px1, kx1), iy1 = std::min(py1, ky1);
      double iw = std::max(0.0, ix1 - ix0), ih = std::max(0.0, iy1 - iy0);
      double inter = iw * ih;
      double uni = pa + (kx1 - kx0) * (ky1 - ky0) - inter;
      if (uni > 0 && (inter / uni) > iou) { suppress = true; break; }
    }
    if (!suppress) kept.push_back(p);
  }
  return kept;
}

// =====================================================================
// ROI containment
// =====================================================================
bool DetectionServer::isRectInRoi(int cx, int cy, int w, int h) const
{
  int roi_w = (roi_.width  != -1) ? roi_.width  : color_image_.cols;
  int roi_h = (roi_.height != -1) ? roi_.height : color_image_.rows;
  int rect_left = cx - w / 2, rect_right = cx + w / 2;
  int rect_top = cy - h / 2,  rect_bottom = cy + h / 2;
  int roi_right = roi_.x + roi_w;
  int roi_bottom = roi_.y + roi_h;
  return (rect_left >= roi_.x && rect_right <= roi_right &&
          rect_top >= roi_.y && rect_bottom <= roi_bottom);
}

// =====================================================================
// 3D point in base_link (with X/Y negation to match UR frame, see Python).
// =====================================================================
std::optional<std::array<double,3>>
DetectionServer::getPoint3D(double u, double v, double z_m) const
{
  if (!camera_info_) return std::nullopt;
  double fx = camera_info_->k[0], fy = camera_info_->k[4];
  double cx = camera_info_->k[2], cy = camera_info_->k[5];

  geometry_msgs::msg::PointStamped p_cam;
  p_cam.header.frame_id = camera_optical_frame_;
  p_cam.header.stamp = now();
  p_cam.point.x = (u - cx) / fx * z_m;
  p_cam.point.y = (v - cy) / fy * z_m;
  p_cam.point.z = z_m;

  geometry_msgs::msg::PointStamped p_base;
  try {
    auto tf = tf_buffer_->lookupTransform(
      base_link_frame_, camera_optical_frame_, tf2::TimePointZero);
    tf2::doTransform(p_cam, p_base, tf);
  } catch (const tf2::TransformException & e) {
    RCLCPP_ERROR(get_logger(), "Transform error: %s", e.what());
    return std::nullopt;
  }
  // Negate X/Y: workspace config uses UR controller frame (rotated 180° about Z).
  return std::array<double,3>{-p_base.point.x, -p_base.point.y, p_base.point.z};
}

// =====================================================================
// Physical width/height in meters from pixel size + region depth
// =====================================================================
std::pair<double,double>
DetectionServer::getPhysicalDims(int cx, int cy, int w, int h, double depth_m) const
{
  if (!camera_info_ || depth_image_.empty()) return {0.0, 0.0};
  double fx = camera_info_->k[0], fy = camera_info_->k[4];
  int left   = std::max(0, std::min(cx - w/2, depth_image_.cols - 1));
  int right  = std::max(0, std::min(cx + w/2, depth_image_.cols - 1));
  int top    = std::max(0, std::min(cy - h/2, depth_image_.rows - 1));
  int bottom = std::max(0, std::min(cy + h/2, depth_image_.rows - 1));

  double sum = 0; int count = 0;
  for (int y = top; y <= bottom; ++y) {
    const uint16_t * row = depth_image_.ptr<uint16_t>(y);
    for (int x = left; x <= right; ++x) {
      if (row[x] != 0) { sum += row[x]; ++count; }
    }
  }
  double region_depth = (count > 0) ? (sum / count / 1000.0) : depth_m;
  if (!std::isfinite(region_depth) || region_depth <= 0) region_depth = depth_m;

  return {(w * region_depth) / fx, (h * region_depth) / fy};
}

// =====================================================================
// Detection service
// =====================================================================
void DetectionServer::detectionCallback(
  const std::shared_ptr<cypick_msgs::srv::DetectedObjects::Request> /*req*/,
  std::shared_ptr<cypick_msgs::srv::DetectedObjects::Response> resp)
{
  RCLCPP_INFO(get_logger(), "------------------------------------------");
  if (color_image_.empty() || depth_image_.empty() || !camera_info_) {
    RCLCPP_WARN(get_logger(),
      "Not all camera data available: color=%s depth=%s camera_info=%s",
      color_image_.empty() ? "MISSING" : "ok",
      depth_image_.empty() ? "MISSING" : "ok",
      camera_info_ ? "ok" : "MISSING");
    resp->success = false;
    resp->message = "Not all camera data available";
    return;
  }

  RCLCPP_INFO(get_logger(), "Image shape: %dx%d", color_image_.cols, color_image_.rows);
  auto preds = runInference(color_image_);
  if (preds.empty()) {
    resp->success = false;
    resp->message = "Empty result from inference server";
    return;
  }

  // Apply confidence + NMS + cap.
  preds.erase(std::remove_if(preds.begin(), preds.end(),
                [&](const Prediction & p){ return p.confidence < confidence_; }),
              preds.end());
  preds = nonMaxSuppress(std::move(preds), iou_threshold_);
  if (static_cast<int>(preds.size()) > max_detections_) {
    std::sort(preds.begin(), preds.end(),
              [](const Prediction & a, const Prediction & b){ return a.confidence > b.confidence; });
    preds.resize(max_detections_);
  }
  if (preds.empty()) {
    resp->success = false;
    resp->message = "--returning 0 detections, no predictions found by inference server";
    return;
  }
  RCLCPP_INFO(get_logger(), "Number of predictions: %zu", preds.size());

  // Sort by confidence (already done implicitly when capped, but cheap).
  std::sort(preds.begin(), preds.end(),
            [](const Prediction & a, const Prediction & b){ return a.confidence > b.confidence; });

  int filtered_count = 0;
  for (const auto & pr : preds) {
    int cx = static_cast<int>(pr.x);
    int cy = static_cast<int>(pr.y);
    int w = static_cast<int>(pr.width);
    int h = static_cast<int>(pr.height);

    if (!isRectInRoi(cx, cy, w, h)) {
      RCLCPP_INFO(get_logger(), "Skipping detection at (%d,%d) - outside ROI", cx, cy);
      continue;
    }
    if (cy >= depth_image_.rows || cx >= depth_image_.cols || cx < 0 || cy < 0) {
      RCLCPP_INFO(get_logger(), "Skipping detection at (%d,%d) - out of depth image", cx, cy);
      continue;
    }

    // 7x7 patch median, valid-fraction gate
    const int half = 3;
    int y0 = std::max(0, cy - half);
    int y1 = std::min(depth_image_.rows, cy + half + 1);
    int x0 = std::max(0, cx - half);
    int x1 = std::min(depth_image_.cols, cx + half + 1);
    std::vector<float> valid;
    int total = (y1 - y0) * (x1 - x0);
    valid.reserve(static_cast<size_t>(total));
    for (int y = y0; y < y1; ++y) {
      const uint16_t * row = depth_image_.ptr<uint16_t>(y);
      for (int x = x0; x < x1; ++x) {
        float d_m = row[x] / 1000.0f;
        if (std::isfinite(d_m) && d_m > min_valid_depth_ && d_m < max_valid_depth_) {
          valid.push_back(d_m);
        }
      }
    }
    if (total == 0 || valid.size() < static_cast<size_t>(total) * 0.30) {
      RCLCPP_INFO(get_logger(),
        "Skipping detection at (%d,%d) - insufficient depth data (%zu/%d valid)",
        cx, cy, valid.size(), total);
      continue;
    }
    std::nth_element(valid.begin(), valid.begin() + valid.size() / 2, valid.end());
    double depth = valid[valid.size() / 2];
    if (depth <= 0 || !std::isfinite(depth)) {
      RCLCPP_INFO(get_logger(),
        "Skipping detection at (%d,%d) due to invalid depth: %.4f", cx, cy, depth);
      continue;
    }

    auto base_xyz = getPoint3D(cx, cy, depth);
    if (!base_xyz) {
      RCLCPP_INFO(get_logger(), "Skipping detection at (%d,%d) - getPoint3D failed", cx, cy);
      continue;
    }
    auto [phys_w, phys_h] = getPhysicalDims(cx, cy, w, h, depth);

    cypick_msgs::msg::Detection d;
    d.class_id = pr.cls;
    d.confidence = static_cast<float>(pr.confidence);
    d.rect_x = cx - w / 2;
    d.rect_y = cy - h / 2;
    d.rect_width = w;
    d.rect_height = h;
    d.center_x = static_cast<float>(cx);
    d.center_y = static_cast<float>(cy);
    d.depth = static_cast<float>(depth);
    d.base_x = static_cast<float>((*base_xyz)[0]);
    d.base_y = static_cast<float>((*base_xyz)[1]);
    d.base_z = static_cast<float>((*base_xyz)[2]);
    d.physical_width = static_cast<float>(phys_w);
    d.physical_height = static_cast<float>(phys_h);
    d.flatness_score = 0.0f;
    d.normal_score = 0.0f;
    resp->detections.push_back(d);
    ++filtered_count;
  }

  RCLCPP_INFO(get_logger(),
    "--returning %d detections after ROI filtering--", filtered_count);
  resp->success = true;
  resp->message = "Success: Found " + std::to_string(filtered_count) + " objects in ROI";

  // Publish full observation bundle (color + cloud + detections).
  try {
    cypick_msgs::msg::DetectionObservation obs;
    obs.header.stamp = now();
    obs.header.frame_id = "base_link";
    obs.detections = resp->detections;

    std_msgs::msg::Header img_hdr;
    img_hdr.stamp = last_color_stamp_.value_or(now());
    img_hdr.frame_id = camera_optical_frame_;
    auto img_msg = cv_bridge::CvImage(img_hdr, "bgr8", color_image_).toImageMsg();
    obs.color_image = *img_msg;

    obs.depth_cloud = depthToCloud(depth_image_, /*stride=*/4);
    obs_pub_->publish(obs);
  } catch (const std::exception & e) {
    RCLCPP_WARN(get_logger(), "Observation publish failed: %s", e.what());
  }
}

// =====================================================================
// Best-pick service — runs detection in-process, then filters/ranks
// =====================================================================
std::string DetectionServer::safetyCheckReason(double x, double y, double z) const
{
  double g = cfg_.end_effector_width / 2.0;
  char buf[160];
  if (z < cfg_.floor)   { std::snprintf(buf, sizeof(buf), "Z %.3f < floor %.3f", z, cfg_.floor); return buf; }
  if (z > cfg_.ceiling) { std::snprintf(buf, sizeof(buf), "Z %.3f > ceiling %.3f", z, cfg_.ceiling); return buf; }
  if (x + g > cfg_.x_max_limit) { std::snprintf(buf, sizeof(buf), "X %.3f > x_max %.3f", x, cfg_.x_max_limit); return buf; }
  if (x - g < cfg_.x_min_limit) { std::snprintf(buf, sizeof(buf), "X %.3f < x_min %.3f", x, cfg_.x_min_limit); return buf; }
  if (y - g < cfg_.y_min_limit) { std::snprintf(buf, sizeof(buf), "Y %.3f < y_min %.3f", y, cfg_.y_min_limit); return buf; }
  if (y + g > cfg_.y_max_limit) { std::snprintf(buf, sizeof(buf), "Y %.3f > y_max %.3f", y, cfg_.y_max_limit); return buf; }
  return "";
}

std::string DetectionServer::dimensionCheckReason(const cypick_msgs::msg::Detection & d) const
{
  if (expected_width_ <= 0.0) return "";
  if (units_ != "mm" && units_ != "in" && units_ != "m") return "";

  double exp_w = expected_width_, exp_l = expected_length_;
  if (units_ == "mm") { exp_w /= 1000.0; exp_l /= 1000.0; }
  else if (units_ == "in") { exp_w *= 0.0254; exp_l *= 0.0254; }

  double tol = tolerance_pct_ / 100.0;
  double exp_min = std::min(exp_w, exp_l), exp_max = std::max(exp_w, exp_l);
  double phy_min = std::min(d.physical_width, d.physical_height);
  double phy_max = std::max(d.physical_width, d.physical_height);

  bool min_match = std::abs(phy_min - exp_min) <= exp_min * tol;
  bool max_match = std::abs(phy_max - exp_max) <= exp_max * tol;
  if (min_match && max_match) return "";

  char buf[200];
  std::snprintf(buf, sizeof(buf),
    "size (%.3fx%.3fm) != expected (%.3fx%.3fm) tol=%.1f%%",
    phy_min, phy_max, exp_min, exp_max, tol * 100.0);
  return buf;
}

void DetectionServer::refreshConfig()
{
  // Re-read live workspace params so dashboard edits take effect.
  cfg_.end_effector_width = get_parameter("robot_motion.end_effector_width").as_double();
  cfg_.floor       = get_parameter("workspace.floor").as_double();
  cfg_.ceiling     = get_parameter("workspace.ceiling").as_double();
  cfg_.x_min_limit = get_parameter("workspace.x_min_limit").as_double();
  cfg_.x_max_limit = get_parameter("workspace.x_max_limit").as_double();
  cfg_.y_min_limit = get_parameter("workspace.y_min_limit").as_double();
  cfg_.y_max_limit = get_parameter("workspace.y_max_limit").as_double();
}

void DetectionServer::bestPickCallback(
  const std::shared_ptr<cypick_msgs::srv::BestPick::Request> req,
  std::shared_ptr<cypick_msgs::srv::BestPick::Response> resp)
{
  RCLCPP_INFO(get_logger(), "------------------------------------------");
  RCLCPP_INFO(get_logger(),
    "Best-pick request: ew=%.3f, el=%.3f, tol=%.3f, units=\"%s\"",
    req->expected_width, req->expected_length,
    req->tolerance_pct, req->units.c_str());

  expected_width_  = req->expected_width;
  expected_length_ = req->expected_length;
  tolerance_pct_   = req->tolerance_pct;
  units_           = req->units;

  // Run detection in-process (no ROS round-trip).
  auto det_req = std::make_shared<cypick_msgs::srv::DetectedObjects::Request>();
  auto det_resp = std::make_shared<cypick_msgs::srv::DetectedObjects::Response>();
  detectionCallback(det_req, det_resp);

  if (!det_resp->success) {
    resp->success = false;
    resp->message = det_resp->message.empty() ? "Detection failed" : det_resp->message;
    resp->detection = cypick_msgs::msg::Detection();
    return;
  }
  if (det_resp->detections.empty()) {
    resp->success = false;
    resp->message = "No suitable objects found";
    resp->detection = cypick_msgs::msg::Detection();
    return;
  }

  // Optional SKU filter
  std::vector<cypick_msgs::msg::Detection> candidates(det_resp->detections.begin(),
                                                       det_resp->detections.end());
  if (!sku_filter_.empty()) {
    std::vector<cypick_msgs::msg::Detection> filt;
    for (const auto & d : candidates) {
      if (d.class_id == sku_filter_) filt.push_back(d);
    }
    RCLCPP_INFO(get_logger(),
      "SKU filter \"%s\": %zu/%zu kept", sku_filter_.c_str(), filt.size(), candidates.size());
    if (filt.empty()) {
      resp->success = false;
      resp->message = "No detections match SKU \"" + sku_filter_ + "\"";
      resp->detection = cypick_msgs::msg::Detection();
      return;
    }
    candidates = std::move(filt);
  }

  refreshConfig();

  std::vector<cypick_msgs::msg::Detection> safe;
  std::vector<std::string> fails;
  for (const auto & d : candidates) {
    auto reason = safetyCheckReason(d.base_x, d.base_y, d.base_z);
    if (!reason.empty()) {
      char buf[256];
      std::snprintf(buf, sizeof(buf), "%s@(%.3f,%.3f,%.3f): %s",
                    d.class_id.c_str(), d.base_x, d.base_y, d.base_z, reason.c_str());
      fails.push_back(buf);
      continue;
    }
    reason = dimensionCheckReason(d);
    if (!reason.empty()) {
      char buf[256];
      std::snprintf(buf, sizeof(buf), "%s@(%.3f,%.3f,%.3f): %s",
                    d.class_id.c_str(), d.base_x, d.base_y, d.base_z, reason.c_str());
      fails.push_back(buf);
      continue;
    }
    safe.push_back(d);
  }

  if (safe.empty()) {
    std::ostringstream os;
    os << "No detections passed checks (" << candidates.size() << " rejected): ";
    for (size_t i = 0; i < fails.size(); ++i) {
      if (i) os << "; ";
      os << fails[i];
    }
    resp->success = false;
    resp->message = os.str();
    resp->detection = cypick_msgs::msg::Detection();
    RCLCPP_WARN(get_logger(), "%s", resp->message.c_str());
    return;
  }

  // Highest item: max base_z
  auto it = std::max_element(safe.begin(), safe.end(),
    [](const cypick_msgs::msg::Detection & a, const cypick_msgs::msg::Detection & b){
      return a.base_z < b.base_z;
    });
  auto best = *it;
  best.pose = geometry_msgs::msg::Pose();
  best.pose.position.x = best.base_x;
  best.pose.position.y = best.base_y;
  best.pose.position.z = best.base_z;
  best.pose.orientation.w = 1.0;

  resp->success = true;
  resp->message = "Best pick found";
  resp->detection = best;
  RCLCPP_INFO(get_logger(),
    "Best pick: (%.3f, %.3f, %.3f), conf=%.3f, %zu safe of %zu total",
    best.base_x, best.base_y, best.base_z, best.confidence, safe.size(), candidates.size());

  try {
    cypick_msgs::msg::BestPickObservation obs;
    obs.header.stamp = now();
    obs.header.frame_id = "base_link";
    best_pick_obs_pub_->publish(obs);
  } catch (const std::exception & e) {
    RCLCPP_WARN(get_logger(), "BestPickObservation publish failed: %s", e.what());
  }
}

// =====================================================================
// Depth → sparse PointCloud2 (stride sampling, mirror of Python helper)
// =====================================================================
sensor_msgs::msg::PointCloud2
DetectionServer::depthToCloud(const cv::Mat & depth, int stride) const
{
  sensor_msgs::msg::PointCloud2 cloud;
  if (depth.empty() || !camera_info_) return cloud;

  double fx = camera_info_->k[0], fy = camera_info_->k[4];
  double cx = camera_info_->k[2], cy = camera_info_->k[5];

  std::vector<std::array<float,3>> points;
  points.reserve(static_cast<size_t>(depth.total()) / (stride * stride));
  for (int v = 0; v < depth.rows; v += stride) {
    const uint16_t * row = depth.ptr<uint16_t>(v);
    for (int u = 0; u < depth.cols; u += stride) {
      float z = row[u] / 1000.0f;
      if (!std::isfinite(z) || z <= 0.0f) continue;
      float x = static_cast<float>((u - cx) * z / fx);
      float y = static_cast<float>((v - cy) * z / fy);
      points.push_back({x, y, z});
    }
  }

  cloud.header.stamp = now();
  cloud.header.frame_id = camera_optical_frame_;
  sensor_msgs::PointCloud2Modifier mod(cloud);
  mod.setPointCloud2FieldsByString(1, "xyz");
  mod.resize(points.size());
  sensor_msgs::PointCloud2Iterator<float> it_x(cloud, "x");
  sensor_msgs::PointCloud2Iterator<float> it_y(cloud, "y");
  sensor_msgs::PointCloud2Iterator<float> it_z(cloud, "z");
  for (const auto & p : points) {
    *it_x = p[0]; *it_y = p[1]; *it_z = p[2];
    ++it_x; ++it_y; ++it_z;
  }
  return cloud;
}

}  // namespace cypick_detection_server
