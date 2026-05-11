// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:srv/MoveRobot.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__MOVE_ROBOT__BUILDER_HPP_
#define CYPICK_MSGS__SRV__DETAIL__MOVE_ROBOT__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/srv/detail/move_robot__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_MoveRobot_Request_target_pose
{
public:
  Init_MoveRobot_Request_target_pose()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::cypick_msgs::srv::MoveRobot_Request target_pose(::cypick_msgs::srv::MoveRobot_Request::_target_pose_type arg)
  {
    msg_.target_pose = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::MoveRobot_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::MoveRobot_Request>()
{
  return cypick_msgs::srv::builder::Init_MoveRobot_Request_target_pose();
}

}  // namespace cypick_msgs


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_MoveRobot_Response_message
{
public:
  explicit Init_MoveRobot_Response_message(::cypick_msgs::srv::MoveRobot_Response & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::MoveRobot_Response message(::cypick_msgs::srv::MoveRobot_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::MoveRobot_Response msg_;
};

class Init_MoveRobot_Response_success
{
public:
  Init_MoveRobot_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_MoveRobot_Response_message success(::cypick_msgs::srv::MoveRobot_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_MoveRobot_Response_message(msg_);
  }

private:
  ::cypick_msgs::srv::MoveRobot_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::MoveRobot_Response>()
{
  return cypick_msgs::srv::builder::Init_MoveRobot_Response_success();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__MOVE_ROBOT__BUILDER_HPP_
