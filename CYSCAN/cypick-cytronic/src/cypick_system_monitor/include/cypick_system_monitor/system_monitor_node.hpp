#pragma once

#include <memory>
#include <string>
#include <vector>

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/bool.hpp>
#include <geometry_msgs/msg/pose_stamped.hpp>
#include <geometry_msgs/msg/transform_stamped.hpp>
#include <sensor_msgs/msg/joint_state.hpp>
#include <tf2_ros/transform_broadcaster.h>

#include <cypick_msgs/msg/grip_quality.hpp>

namespace ur_rtde { class RTDEReceiveInterface; }

namespace cypick_system_monitor
{

class SystemMonitor : public rclcpp::Node
{
public:
  SystemMonitor();
  ~SystemMonitor() override;

private:
  // ---- params ----
  std::string robot_ip_;
  double poll_rate_hz_ = 10.0;
  std::string base_frame_;
  std::string tool_frame_;
  std::vector<std::string> joint_names_;

  int tote_present_input_ = 0;
  int autobagger_connected_input_ = 2;
  int autobag_ready_input_ = 0;
  int autobag_error_input_ = 1;
  int drop_detector_input_ = 7;
  int vacuum_switch_out1_tool_input_ = 16;
  int vacuum_switch_out2_tool_input_ = 17;
  int vacuum_output_ = 4;
  int robot_moving_rtde_register_ = 12;
  int robot_in_or_over_bin_rtde_register_ = 13;
  int drop_verified_rtde_register_ = 14;

  // ---- RTDE state ----
  std::unique_ptr<ur_rtde::RTDEReceiveInterface> rtde_;
  bool is_connected_ = false;
  bool last_is_connected_ = false;
  int reconnect_attempts_ = 0;
  std::string last_mode_str_;

  // ---- publishers ----
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr tote_present_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr vacuum_on_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr robot_moving_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr robot_in_or_over_bin_pub_;
  // True ⇔ drop URScript saw a HIGH→LOW→HIGH beam-break inside its window.
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr drop_verified_pub_;
  rclcpp::Publisher<cypick_msgs::msg::GripQuality>::SharedPtr suction_grasp_quality_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr system_monitor_connected_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr robot_ready_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr autobagger_connected_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr autobag_ready_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr autobag_error_pub_;
  rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr drop_detector_connected_pub_;

  rclcpp::Publisher<geometry_msgs::msg::PoseStamped>::SharedPtr tcp_pose_pub_;
  rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr joint_state_pub_;
  std::unique_ptr<tf2_ros::TransformBroadcaster> tf_broadcaster_;

  rclcpp::TimerBase::SharedPtr timer_;

  // ---- helpers ----
  void attemptConnect();
  void poll();
  bool isRobotReadyForProgram();
  void publishTcpPoseAndTf(const rclcpp::Time & stamp);
  void publishJointStates(const rclcpp::Time & stamp);
  static std::array<double, 4> rvecToQuat(double rx, double ry, double rz);
};

}  // namespace cypick_system_monitor
