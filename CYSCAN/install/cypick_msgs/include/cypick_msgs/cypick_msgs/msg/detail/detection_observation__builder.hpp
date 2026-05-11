// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:msg/DetectionObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__BUILDER_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/msg/detail/detection_observation__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace msg
{

namespace builder
{

class Init_DetectionObservation_log
{
public:
  explicit Init_DetectionObservation_log(::cypick_msgs::msg::DetectionObservation & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::msg::DetectionObservation log(::cypick_msgs::msg::DetectionObservation::_log_type arg)
  {
    msg_.log = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::msg::DetectionObservation msg_;
};

class Init_DetectionObservation_depth_cloud
{
public:
  explicit Init_DetectionObservation_depth_cloud(::cypick_msgs::msg::DetectionObservation & msg)
  : msg_(msg)
  {}
  Init_DetectionObservation_log depth_cloud(::cypick_msgs::msg::DetectionObservation::_depth_cloud_type arg)
  {
    msg_.depth_cloud = std::move(arg);
    return Init_DetectionObservation_log(msg_);
  }

private:
  ::cypick_msgs::msg::DetectionObservation msg_;
};

class Init_DetectionObservation_color_image
{
public:
  explicit Init_DetectionObservation_color_image(::cypick_msgs::msg::DetectionObservation & msg)
  : msg_(msg)
  {}
  Init_DetectionObservation_depth_cloud color_image(::cypick_msgs::msg::DetectionObservation::_color_image_type arg)
  {
    msg_.color_image = std::move(arg);
    return Init_DetectionObservation_depth_cloud(msg_);
  }

private:
  ::cypick_msgs::msg::DetectionObservation msg_;
};

class Init_DetectionObservation_detections
{
public:
  explicit Init_DetectionObservation_detections(::cypick_msgs::msg::DetectionObservation & msg)
  : msg_(msg)
  {}
  Init_DetectionObservation_color_image detections(::cypick_msgs::msg::DetectionObservation::_detections_type arg)
  {
    msg_.detections = std::move(arg);
    return Init_DetectionObservation_color_image(msg_);
  }

private:
  ::cypick_msgs::msg::DetectionObservation msg_;
};

class Init_DetectionObservation_header
{
public:
  Init_DetectionObservation_header()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_DetectionObservation_detections header(::cypick_msgs::msg::DetectionObservation::_header_type arg)
  {
    msg_.header = std::move(arg);
    return Init_DetectionObservation_detections(msg_);
  }

private:
  ::cypick_msgs::msg::DetectionObservation msg_;
};

}  // namespace builder

}  // namespace msg

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::msg::DetectionObservation>()
{
  return cypick_msgs::msg::builder::Init_DetectionObservation_header();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__BUILDER_HPP_
