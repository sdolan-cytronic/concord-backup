#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

#include <opencv2/core.hpp>

#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <geometry_msgs/msg/pose.hpp>
#include <tf2_ros/buffer.h>
#include <tf2_ros/transform_listener.h>

#include <cypick_msgs/srv/detected_objects.hpp>
#include <cypick_msgs/srv/best_pick.hpp>
#include <cypick_msgs/msg/detection.hpp>
#include <cypick_msgs/msg/detection_observation.hpp>
#include <cypick_msgs/msg/best_pick_observation.hpp>

#include <rcl_interfaces/msg/set_parameters_result.hpp>

namespace cypick_detection_server
{

struct Prediction {
  double x = 0.0;
  double y = 0.0;
  double width = 0.0;
  double height = 0.0;
  double confidence = 0.0;
  std::string cls;
};

class DetectionServer : public rclcpp::Node
{
public:
  DetectionServer();

private:
  // ---- subscribers / state ----
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr color_sub_;
  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr depth_sub_;
  rclcpp::Subscription<sensor_msgs::msg::CameraInfo>::SharedPtr cam_info_sub_;

  rclcpp::Service<cypick_msgs::srv::DetectedObjects>::SharedPtr det_srv_;
  rclcpp::Service<cypick_msgs::srv::BestPick>::SharedPtr best_pick_srv_;

  rclcpp::Publisher<cypick_msgs::msg::DetectionObservation>::SharedPtr obs_pub_;
  rclcpp::Publisher<cypick_msgs::msg::BestPickObservation>::SharedPtr best_pick_obs_pub_;

  rclcpp::TimerBase::SharedPtr heartbeat_timer_;

  rclcpp::node_interfaces::OnSetParametersCallbackHandle::SharedPtr param_cb_handle_;

  std::shared_ptr<tf2_ros::Buffer> tf_buffer_;
  std::shared_ptr<tf2_ros::TransformListener> tf_listener_;

  // Cached frames (single-threaded executor → no mutex needed)
  cv::Mat color_image_;            // BGR8
  cv::Mat depth_image_;            // 16UC1 millimeters
  sensor_msgs::msg::CameraInfo::SharedPtr camera_info_;
  std::optional<builtin_interfaces::msg::Time> last_color_stamp_;

  // ---- detection params ----
  std::string api_url_;
  std::string api_key_;
  std::string workspace_;
  std::string workflow_;
  double confidence_;
  double iou_threshold_;
  int max_detections_;

  struct Roi { int x = 0, y = 0, width = -1, height = -1; } roi_;

  double min_valid_depth_;
  double max_valid_depth_;

  std::string camera_optical_frame_;
  std::string base_link_frame_;

  // ---- best-pick params ----
  struct WsConfig {
    double end_effector_width = 0.050;
    double floor       = -0.204;
    double ceiling     =  0.230;
    double x_min_limit = -0.273;
    double x_max_limit =  0.269;
    double y_min_limit =  0.424;
    double y_max_limit =  0.742;
  } cfg_;

  // Per-request size-gate
  double expected_width_  = 0.0;
  double expected_length_ = 0.0;
  double tolerance_pct_   = 0.0;
  std::string units_;

  std::string sku_filter_;

  // ---- callbacks ----
  void onColor(const sensor_msgs::msg::Image::SharedPtr msg);
  void onDepth(const sensor_msgs::msg::Image::SharedPtr msg);
  void onCameraInfo(const sensor_msgs::msg::CameraInfo::SharedPtr msg);
  void heartbeat();

  void detectionCallback(
    const std::shared_ptr<cypick_msgs::srv::DetectedObjects::Request> req,
    std::shared_ptr<cypick_msgs::srv::DetectedObjects::Response> resp);

  void bestPickCallback(
    const std::shared_ptr<cypick_msgs::srv::BestPick::Request> req,
    std::shared_ptr<cypick_msgs::srv::BestPick::Response> resp);

  rcl_interfaces::msg::SetParametersResult onParamsChanged(
    const std::vector<rclcpp::Parameter> & params);

  // ---- helpers ----
  std::vector<Prediction> runInference(const cv::Mat & bgr) const;
  static std::vector<Prediction> nonMaxSuppress(std::vector<Prediction> preds, double iou);

  bool isRectInRoi(int cx, int cy, int w, int h) const;

  std::optional<std::array<double,3>> getPoint3D(double u, double v, double z_m) const;
  std::pair<double,double> getPhysicalDims(int cx, int cy, int w, int h, double depth_m) const;

  // returns failure reason, or empty string if safe / OK
  std::string safetyCheckReason(double x, double y, double z) const;
  std::string dimensionCheckReason(const cypick_msgs::msg::Detection & d) const;

  void refreshConfig();
  sensor_msgs::msg::PointCloud2 depthToCloud(const cv::Mat & depth, int stride = 4) const;
};

}  // namespace cypick_detection_server
