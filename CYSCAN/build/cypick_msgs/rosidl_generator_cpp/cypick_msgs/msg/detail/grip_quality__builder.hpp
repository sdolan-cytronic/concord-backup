// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__BUILDER_HPP_
#define CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/msg/detail/grip_quality__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace msg
{

namespace builder
{

class Init_GripQuality_quality
{
public:
  Init_GripQuality_quality()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::cypick_msgs::msg::GripQuality quality(::cypick_msgs::msg::GripQuality::_quality_type arg)
  {
    msg_.quality = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::msg::GripQuality msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::msg::GripQuality>()
{
  return cypick_msgs::msg::builder::Init_GripQuality_quality();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__BUILDER_HPP_
