// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:msg/BestPickObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__BUILDER_HPP_
#define CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/msg/detail/best_pick_observation__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace msg
{

namespace builder
{

class Init_BestPickObservation_log
{
public:
  explicit Init_BestPickObservation_log(::cypick_msgs::msg::BestPickObservation & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::msg::BestPickObservation log(::cypick_msgs::msg::BestPickObservation::_log_type arg)
  {
    msg_.log = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::msg::BestPickObservation msg_;
};

class Init_BestPickObservation_header
{
public:
  Init_BestPickObservation_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BestPickObservation_log header(::cypick_msgs::msg::BestPickObservation::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_BestPickObservation_log(msg_);
  }

private:
  ::cypick_msgs::msg::BestPickObservation msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::msg::BestPickObservation>()
{
  return cypick_msgs::msg::builder::Init_BestPickObservation_header();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__BUILDER_HPP_
