// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__BUILDER_HPP_
#define CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/msg/detail/robot_server_observation__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace msg
{

namespace builder
{

class Init_RobotServerObservation_log
{
public:
  explicit Init_RobotServerObservation_log(::cypick_msgs::msg::RobotServerObservation & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::msg::RobotServerObservation log(::cypick_msgs::msg::RobotServerObservation::_log_type arg)
  {
    msg_.log = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::msg::RobotServerObservation msg_;
};

class Init_RobotServerObservation_target_pose_valid
{
public:
  explicit Init_RobotServerObservation_target_pose_valid(::cypick_msgs::msg::RobotServerObservation & msg)
  : msg_(msg)
  {}
  Init_RobotServerObservation_log target_pose_valid(::cypick_msgs::msg::RobotServerObservation::_target_pose_valid_type arg)
  {
    msg_.target_pose_valid = std::move(arg);
    return Init_RobotServerObservation_log(msg_);
  }

private:
  ::cypick_msgs::msg::RobotServerObservation msg_;
};

class Init_RobotServerObservation_target_pose
{
public:
  explicit Init_RobotServerObservation_target_pose(::cypick_msgs::msg::RobotServerObservation & msg)
  : msg_(msg)
  {}
  Init_RobotServerObservation_target_pose_valid target_pose(::cypick_msgs::msg::RobotServerObservation::_target_pose_type arg)
  {
    msg_.target_pose = std::move(arg);
    return Init_RobotServerObservation_target_pose_valid(msg_);
  }

private:
  ::cypick_msgs::msg::RobotServerObservation msg_;
};

class Init_RobotServerObservation_header
{
public:
  Init_RobotServerObservation_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_RobotServerObservation_target_pose header(::cypick_msgs::msg::RobotServerObservation::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_RobotServerObservation_target_pose(msg_);
  }

private:
  ::cypick_msgs::msg::RobotServerObservation msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::msg::RobotServerObservation>()
{
  return cypick_msgs::msg::builder::Init_RobotServerObservation_header();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__BUILDER_HPP_
