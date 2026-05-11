// system_monitor (C++) — RTDE-only state publisher for the UR10e.
// Faithful port of cypick.system_monitor (Python).
//
// Polls the UR controller via ur_rtde::RTDEReceiveInterface at
// system_monitor.poll_rate_hz (default 10 Hz) and publishes:
//   /joint_states, /robot_tcp_pose, /robot_ready, /robot_moving,
//   /robot_in_or_over_bin, /vacuum_on, /tote_present, /autobagger_connected,
//   /suction_grasp_quality, /system_monitor_connected
// Also broadcasts the base_link → tool0 TF.

#include "cypick_system_monitor/system_monitor_node.hpp"

#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <unordered_map>

#include <ur_rtde/rtde_receive_interface.h>

namespace cypick_system_monitor
{

SystemMonitor::SystemMonitor()
: Node("system_monitor")
{
  // ---- params (declare with system_config.yaml-compatible names) ----
  tote_present_input_                  = declare_parameter<int>("io_pins.tote_present_input", 0);
  autobagger_connected_input_          = declare_parameter<int>("io_pins.autobagger_connected_input", 2);
  autobag_ready_input_                 = declare_parameter<int>("io_pins.autobag_ready_input", 0);
  autobag_error_input_                 = declare_parameter<int>("io_pins.autobag_error_input", 1);
  drop_detector_input_                 = declare_parameter<int>("io_pins.drop_detector_input", 7);
  vacuum_switch_out1_tool_input_       = declare_parameter<int>("io_pins.vacuum_switch_out1_tool_input", 16);
  vacuum_switch_out2_tool_input_       = declare_parameter<int>("io_pins.vacuum_switch_out2_tool_input", 17);
  vacuum_output_                       = declare_parameter<int>("io_pins.vacuum_output", 4);
  robot_moving_rtde_register_          = declare_parameter<int>("io_pins.robot_moving_rtde_register", 12);
  robot_in_or_over_bin_rtde_register_  = declare_parameter<int>("io_pins.robot_in_or_over_bin_rtde_register", 13);
  drop_verified_rtde_register_         = declare_parameter<int>("io_pins.drop_verified_rtde_register",         14);

  robot_ip_     = declare_parameter<std::string>("network.robot_ip", "192.168.203.105");
  poll_rate_hz_ = declare_parameter<double>("system_monitor.poll_rate_hz", 10.0);
  base_frame_   = declare_parameter<std::string>("frames.base_frame", "base_link");
  tool_frame_   = declare_parameter<std::string>("frames.tool_frame", "tool0");
  joint_names_  = declare_parameter<std::vector<std::string>>(
    "system_monitor.joint_names",
    {"shoulder_pan_joint", "shoulder_lift_joint", "elbow_joint",
     "wrist_1_joint", "wrist_2_joint", "wrist_3_joint"});

  // ---- publishers ----
  tote_present_pub_              = create_publisher<std_msgs::msg::Bool>("/tote_present", 10);
  vacuum_on_pub_                 = create_publisher<std_msgs::msg::Bool>("/vacuum_on", 10);
  robot_moving_pub_              = create_publisher<std_msgs::msg::Bool>("/robot_moving", 10);
  robot_in_or_over_bin_pub_      = create_publisher<std_msgs::msg::Bool>("/robot_in_or_over_bin", 10);
  drop_verified_pub_             = create_publisher<std_msgs::msg::Bool>("/drop_verified", 10);
  suction_grasp_quality_pub_     = create_publisher<cypick_msgs::msg::GripQuality>("/suction_grasp_quality", 10);
  system_monitor_connected_pub_  = create_publisher<std_msgs::msg::Bool>("/system_monitor_connected", 10);
  robot_ready_pub_               = create_publisher<std_msgs::msg::Bool>("/robot_ready", 10);
  autobagger_connected_pub_      = create_publisher<std_msgs::msg::Bool>("/autobagger_connected", 10);
  autobag_ready_pub_             = create_publisher<std_msgs::msg::Bool>("/autobag_ready", 10);
  autobag_error_pub_             = create_publisher<std_msgs::msg::Bool>("/autobag_error", 10);
  drop_detector_connected_pub_   = create_publisher<std_msgs::msg::Bool>("/drop_detector_connected", 10);

  tcp_pose_pub_                  = create_publisher<geometry_msgs::msg::PoseStamped>("/robot_tcp_pose", 10);
  joint_state_pub_               = create_publisher<sensor_msgs::msg::JointState>("/joint_states", 10);
  tf_broadcaster_                = std::make_unique<tf2_ros::TransformBroadcaster>(*this);

  // Initial connection attempt (non-blocking).
  attemptConnect();

  // 10 Hz default poll.
  auto period = std::chrono::duration_cast<std::chrono::nanoseconds>(
    std::chrono::duration<double>(1.0 / poll_rate_hz_));
  timer_ = create_wall_timer(period, std::bind(&SystemMonitor::poll, this));

  RCLCPP_INFO(get_logger(), "system_monitor polling at %.1f Hz", poll_rate_hz_);
}

SystemMonitor::~SystemMonitor()
{
  if (rtde_) {
    try {
      rtde_->disconnect();
      RCLCPP_INFO(get_logger(), "RTDE disconnected");
    } catch (const std::exception & e) {
      RCLCPP_WARN(get_logger(), "RTDE disconnect error: %s", e.what());
    }
  }
}

// =====================================================================
// Connection
// =====================================================================
void SystemMonitor::attemptConnect()
{
  RCLCPP_INFO(get_logger(), "Attempting to connect to robot at %s...", robot_ip_.c_str());
  if (rtde_) {
    try { rtde_->disconnect(); } catch (...) {}
    rtde_.reset();
  }
  try {
    rtde_ = std::make_unique<ur_rtde::RTDEReceiveInterface>(robot_ip_);
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Connection to robot failed: %s", e.what());
    is_connected_ = false;
    rtde_.reset();
    return;
  }

  if (!rtde_->isConnected()) {
    RCLCPP_WARN(get_logger(), "RTDE interface created but isConnected() returned false");
    try { rtde_->disconnect(); } catch (...) {}
    rtde_.reset();
    is_connected_ = false;
    return;
  }

  // Test read to confirm.
  try {
    (void)rtde_->getDigitalInState(0);
    is_connected_ = true;
    reconnect_attempts_ = 0;
    RCLCPP_INFO(get_logger(), "Successfully connected to robot via RTDE");
  } catch (const std::exception & e) {
    RCLCPP_WARN(get_logger(), "RTDE test read failed: %s", e.what());
    try { rtde_->disconnect(); } catch (...) {}
    rtde_.reset();
    is_connected_ = false;
  }
}

// =====================================================================
// Robot-mode + safety-mode gating
// =====================================================================
bool SystemMonitor::isRobotReadyForProgram()
{
  if (!is_connected_ || !rtde_) return false;

  static const std::unordered_map<int, const char *> robot_mode_names = {
    {-1, "DISCONNECTED"}, {0, "CONFIRM_SAFETY"}, {1, "BOOTING"}, {2, "POWER_OFF"},
    {3, "POWER_ON"}, {4, "IDLE"}, {5, "BACKDRIVE"}, {6, "RUNNING"},
    {7, "UPDATING_FIRMWARE"},
  };
  static const std::unordered_map<int, const char *> safety_mode_names = {
    {1, "NORMAL"}, {2, "REDUCED"}, {3, "PROTECTIVE_STOP"}, {4, "RECOVERY"},
    {5, "SAFEGUARD_STOP"}, {6, "SYSTEM_EMERGENCY_STOP"}, {7, "ROBOT_EMERGENCY_STOP"},
    {8, "VIOLATION"}, {9, "FAULT"},
  };

  try {
    int rm = static_cast<int>(rtde_->getRobotMode());
    int sm = static_cast<int>(rtde_->getSafetyMode());
    auto rm_name = robot_mode_names.count(rm) ? robot_mode_names.at(rm) : "UNKNOWN";
    auto sm_name = safety_mode_names.count(sm) ? safety_mode_names.at(sm) : "UNKNOWN";

    char buf[160];
    std::snprintf(buf, sizeof(buf),
                  "robot_mode=%d (%s), safety_mode=%d (%s)", rm, rm_name, sm, sm_name);
    if (last_mode_str_ != buf) {
      RCLCPP_INFO(get_logger(), "Robot mode changed: %s", buf);
      last_mode_str_ = buf;
    }
    return (rm == 6 || rm == 7) && (sm == 1);
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Error checking robot readiness: %s", e.what());
    return false;
  }
}

// =====================================================================
// Pose + TF
// =====================================================================
std::array<double, 4>
SystemMonitor::rvecToQuat(double rx, double ry, double rz)
{
  double angle = std::sqrt(rx * rx + ry * ry + rz * rz);
  if (angle < 1e-12) return {0.0, 0.0, 0.0, 1.0};
  double s = std::sin(angle / 2.0);
  return {(rx / angle) * s, (ry / angle) * s, (rz / angle) * s, std::cos(angle / 2.0)};
}

void SystemMonitor::publishTcpPoseAndTf(const rclcpp::Time & stamp)
{
  try {
    auto tcp = rtde_->getActualTCPPose();  // [x,y,z,rx,ry,rz]
    if (tcp.size() < 6) return;
    auto q = rvecToQuat(tcp[3], tcp[4], tcp[5]);

    geometry_msgs::msg::PoseStamped pose;
    pose.header.stamp = stamp;
    pose.header.frame_id = base_frame_;
    pose.pose.position.x = tcp[0];
    pose.pose.position.y = tcp[1];
    pose.pose.position.z = tcp[2];
    pose.pose.orientation.x = q[0];
    pose.pose.orientation.y = q[1];
    pose.pose.orientation.z = q[2];
    pose.pose.orientation.w = q[3];
    tcp_pose_pub_->publish(pose);

    geometry_msgs::msg::TransformStamped t;
    t.header.stamp = stamp;
    t.header.frame_id = base_frame_;
    t.child_frame_id = tool_frame_;
    t.transform.translation.x = tcp[0];
    t.transform.translation.y = tcp[1];
    t.transform.translation.z = tcp[2];
    t.transform.rotation.x = q[0];
    t.transform.rotation.y = q[1];
    t.transform.rotation.z = q[2];
    t.transform.rotation.w = q[3];
    tf_broadcaster_->sendTransform(t);
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Error publishing TCP pose/TF: %s", e.what());
  }
}

void SystemMonitor::publishJointStates(const rclcpp::Time & stamp)
{
  try {
    auto q = rtde_->getActualQ();
    sensor_msgs::msg::JointState msg;
    msg.header.stamp = stamp;
    if (joint_names_.size() == q.size()) msg.name = joint_names_;
    msg.position.assign(q.begin(), q.end());
    joint_state_pub_->publish(msg);
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Error publishing joint states: %s", e.what());
  }
}

// =====================================================================
// Main poll
// =====================================================================
void SystemMonitor::poll()
{
  try {
    is_connected_ = (rtde_ && rtde_->isConnected());

    if (is_connected_ && !last_is_connected_) {
      RCLCPP_INFO(get_logger(), "RTDE Receive Interface is connected");
    } else if (!is_connected_ && last_is_connected_) {
      RCLCPP_WARN(get_logger(), "RTDE Receive Interface is NOT connected");
    }
    last_is_connected_ = is_connected_;

    auto stamp = now();

    if (is_connected_) {
      try {
        bool tote_present     = rtde_->getDigitalInState(tote_present_input_);
        (void)tote_present;  // tote gating disabled — always publishes true (matches Python)
        bool vacuum_on        = rtde_->getDigitalOutState(vacuum_output_);
        uint64_t tool_inputs  = rtde_->getActualDigitalInputBits();
        bool vac1 = (tool_inputs >> vacuum_switch_out1_tool_input_) & 0x1;
        bool vac2 = (tool_inputs >> vacuum_switch_out2_tool_input_) & 0x1;
        bool suction_on       = vac1 || vac2;
        bool robot_moving     = rtde_->getOutputIntRegister(robot_moving_rtde_register_) != 0;
        bool robot_in_or_over_bin =
          rtde_->getOutputIntRegister(robot_in_or_over_bin_rtde_register_) != 0;
        bool drop_verified    = rtde_->getOutputIntRegister(drop_verified_rtde_register_) != 0;

        std_msgs::msg::Bool bmsg;
        bmsg.data = true;                 tote_present_pub_->publish(bmsg);
        bmsg.data = vacuum_on;            vacuum_on_pub_->publish(bmsg);
        bmsg.data = robot_moving;         robot_moving_pub_->publish(bmsg);
        bmsg.data = robot_in_or_over_bin; robot_in_or_over_bin_pub_->publish(bmsg);
        bmsg.data = drop_verified;        drop_verified_pub_->publish(bmsg);

        cypick_msgs::msg::GripQuality gq;
        gq.quality = suction_on ? cypick_msgs::msg::GripQuality::GOOD_GRIP
                                : cypick_msgs::msg::GripQuality::NO_GRIP;
        suction_grasp_quality_pub_->publish(gq);

        bmsg.data = isRobotReadyForProgram();
        robot_ready_pub_->publish(bmsg);

        bmsg.data = rtde_->getDigitalInState(autobagger_connected_input_);
        autobagger_connected_pub_->publish(bmsg);

        bmsg.data = rtde_->getDigitalInState(autobag_ready_input_);
        autobag_ready_pub_->publish(bmsg);

        bmsg.data = rtde_->getDigitalInState(autobag_error_input_);
        autobag_error_pub_->publish(bmsg);

        // Drop detector: PLC DI is normally HIGH when the detector is wired
        // and powered. Publish the raw state — operator UI treats true=ok.
        bmsg.data = rtde_->getDigitalInState(drop_detector_input_);
        drop_detector_connected_pub_->publish(bmsg);

        publishTcpPoseAndTf(stamp);
        publishJointStates(stamp);
      } catch (const std::exception & e) {
        RCLCPP_ERROR(get_logger(), "Error polling robot states: %s", e.what());
        is_connected_ = false;
        std_msgs::msg::Bool bmsg; bmsg.data = false;
        robot_ready_pub_->publish(bmsg);
        autobagger_connected_pub_->publish(bmsg);
        autobag_ready_pub_->publish(bmsg);
        autobag_error_pub_->publish(bmsg);
        drop_detector_connected_pub_->publish(bmsg);
      }
    } else {
      ++reconnect_attempts_;
      // Try every 20 polls (~2 s @ 10 Hz) — matches Python backoff.
      if (reconnect_attempts_ % 20 == 1) attemptConnect();
      std_msgs::msg::Bool bmsg; bmsg.data = false;
      robot_ready_pub_->publish(bmsg);
      autobagger_connected_pub_->publish(bmsg);
      autobag_ready_pub_->publish(bmsg);
      autobag_error_pub_->publish(bmsg);
      drop_detector_connected_pub_->publish(bmsg);
    }
  } catch (const std::exception & e) {
    RCLCPP_ERROR(get_logger(), "Error in poll(): %s", e.what());
    is_connected_ = false;
    std_msgs::msg::Bool bmsg; bmsg.data = false;
    robot_ready_pub_->publish(bmsg);
    autobagger_connected_pub_->publish(bmsg);
    autobag_ready_pub_->publish(bmsg);
    autobag_error_pub_->publish(bmsg);
    drop_detector_connected_pub_->publish(bmsg);
  }

  // Always publish connection state every cycle.
  std_msgs::msg::Bool conn; conn.data = is_connected_;
  system_monitor_connected_pub_->publish(conn);
}

}  // namespace cypick_system_monitor
