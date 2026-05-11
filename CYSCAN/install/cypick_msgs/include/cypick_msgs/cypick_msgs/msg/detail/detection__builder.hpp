// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:msg/Detection.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/msg/detail/detection__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace msg
{

namespace builder
{

class Init_Detection_pose
{
public:
  explicit Init_Detection_pose(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::msg::Detection pose(::cypick_msgs::msg::Detection::_pose_type arg)
  {
    msg_.pose = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_physical_height
{
public:
  explicit Init_Detection_physical_height(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_pose physical_height(::cypick_msgs::msg::Detection::_physical_height_type arg)
  {
    msg_.physical_height = std::move(arg);
    return Init_Detection_pose(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_physical_width
{
public:
  explicit Init_Detection_physical_width(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_physical_height physical_width(::cypick_msgs::msg::Detection::_physical_width_type arg)
  {
    msg_.physical_width = std::move(arg);
    return Init_Detection_physical_height(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_base_z
{
public:
  explicit Init_Detection_base_z(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_physical_width base_z(::cypick_msgs::msg::Detection::_base_z_type arg)
  {
    msg_.base_z = std::move(arg);
    return Init_Detection_physical_width(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_base_y
{
public:
  explicit Init_Detection_base_y(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_base_z base_y(::cypick_msgs::msg::Detection::_base_y_type arg)
  {
    msg_.base_y = std::move(arg);
    return Init_Detection_base_z(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_base_x
{
public:
  explicit Init_Detection_base_x(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_base_y base_x(::cypick_msgs::msg::Detection::_base_x_type arg)
  {
    msg_.base_x = std::move(arg);
    return Init_Detection_base_y(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_normal_score
{
public:
  explicit Init_Detection_normal_score(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_base_x normal_score(::cypick_msgs::msg::Detection::_normal_score_type arg)
  {
    msg_.normal_score = std::move(arg);
    return Init_Detection_base_x(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_flatness_score
{
public:
  explicit Init_Detection_flatness_score(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_normal_score flatness_score(::cypick_msgs::msg::Detection::_flatness_score_type arg)
  {
    msg_.flatness_score = std::move(arg);
    return Init_Detection_normal_score(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_depth
{
public:
  explicit Init_Detection_depth(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_flatness_score depth(::cypick_msgs::msg::Detection::_depth_type arg)
  {
    msg_.depth = std::move(arg);
    return Init_Detection_flatness_score(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_center_y
{
public:
  explicit Init_Detection_center_y(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_depth center_y(::cypick_msgs::msg::Detection::_center_y_type arg)
  {
    msg_.center_y = std::move(arg);
    return Init_Detection_depth(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_center_x
{
public:
  explicit Init_Detection_center_x(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_center_y center_x(::cypick_msgs::msg::Detection::_center_x_type arg)
  {
    msg_.center_x = std::move(arg);
    return Init_Detection_center_y(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_rect_height
{
public:
  explicit Init_Detection_rect_height(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_center_x rect_height(::cypick_msgs::msg::Detection::_rect_height_type arg)
  {
    msg_.rect_height = std::move(arg);
    return Init_Detection_center_x(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_rect_width
{
public:
  explicit Init_Detection_rect_width(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_rect_height rect_width(::cypick_msgs::msg::Detection::_rect_width_type arg)
  {
    msg_.rect_width = std::move(arg);
    return Init_Detection_rect_height(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_rect_y
{
public:
  explicit Init_Detection_rect_y(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_rect_width rect_y(::cypick_msgs::msg::Detection::_rect_y_type arg)
  {
    msg_.rect_y = std::move(arg);
    return Init_Detection_rect_width(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_rect_x
{
public:
  explicit Init_Detection_rect_x(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_rect_y rect_x(::cypick_msgs::msg::Detection::_rect_x_type arg)
  {
    msg_.rect_x = std::move(arg);
    return Init_Detection_rect_y(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_confidence
{
public:
  explicit Init_Detection_confidence(::cypick_msgs::msg::Detection & msg)
  : msg_(msg)
  {}
  Init_Detection_rect_x confidence(::cypick_msgs::msg::Detection::_confidence_type arg)
  {
    msg_.confidence = std::move(arg);
    return Init_Detection_rect_x(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

class Init_Detection_class_id
{
public:
  Init_Detection_class_id()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_Detection_confidence class_id(::cypick_msgs::msg::Detection::_class_id_type arg)
  {
    msg_.class_id = std::move(arg);
    return Init_Detection_confidence(msg_);
  }

private:
  ::cypick_msgs::msg::Detection msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::msg::Detection>()
{
  return cypick_msgs::msg::builder::Init_Detection_class_id();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION__BUILDER_HPP_
