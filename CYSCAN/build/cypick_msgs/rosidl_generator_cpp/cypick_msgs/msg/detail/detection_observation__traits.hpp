// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:msg/DetectionObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__TRAITS_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/msg/detail/detection_observation__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'detections'
#include "cypick_msgs/msg/detail/detection__traits.hpp"
// Member 'color_image'
#include "sensor_msgs/msg/detail/image__traits.hpp"
// Member 'depth_cloud'
#include "sensor_msgs/msg/detail/point_cloud2__traits.hpp"

namespace cypick_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const DetectionObservation & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: detections
  {
    if (msg.detections.size() == 0) {
      out << "detections: []";
    } else {
      out << "detections: [";
      size_t pending_items = msg.detections.size();
      for (auto item : msg.detections) {
        to_flow_style_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
    out << ", ";
  }

  // member: color_image
  {
    out << "color_image: ";
    to_flow_style_yaml(msg.color_image, out);
    out << ", ";
  }

  // member: depth_cloud
  {
    out << "depth_cloud: ";
    to_flow_style_yaml(msg.depth_cloud, out);
    out << ", ";
  }

  // member: log
  {
    if (msg.log.size() == 0) {
      out << "log: []";
    } else {
      out << "log: [";
      size_t pending_items = msg.log.size();
      for (auto item : msg.log) {
        rosidl_generator_traits::value_to_yaml(item, out);
        if (--pending_items > 0) {
          out << ", ";
        }
      }
      out << "]";
    }
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const DetectionObservation & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: header
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "header:\n";
    to_block_style_yaml(msg.header, out, indentation + 2);
  }

  // member: detections
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.detections.size() == 0) {
      out << "detections: []\n";
    } else {
      out << "detections:\n";
      for (auto item : msg.detections) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "-\n";
        to_block_style_yaml(item, out, indentation + 2);
      }
    }
  }

  // member: color_image
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "color_image:\n";
    to_block_style_yaml(msg.color_image, out, indentation + 2);
  }

  // member: depth_cloud
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "depth_cloud:\n";
    to_block_style_yaml(msg.depth_cloud, out, indentation + 2);
  }

  // member: log
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    if (msg.log.size() == 0) {
      out << "log: []\n";
    } else {
      out << "log:\n";
      for (auto item : msg.log) {
        if (indentation > 0) {
          out << std::string(indentation, ' ');
        }
        out << "- ";
        rosidl_generator_traits::value_to_yaml(item, out);
        out << "\n";
      }
    }
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const DetectionObservation & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace msg

}  // namespace cypick_msgs

namespace rosidl_generator_traits
{

[[deprecated("use cypick_msgs::msg::to_block_style_yaml() instead")]]
inline void to_yaml(
  const cypick_msgs::msg::DetectionObservation & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::msg::DetectionObservation & msg)
{
  return cypick_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::msg::DetectionObservation>()
{
  return "cypick_msgs::msg::DetectionObservation";
}

template<>
inline const char * name<cypick_msgs::msg::DetectionObservation>()
{
  return "cypick_msgs/msg/DetectionObservation";
}

template<>
struct has_fixed_size<cypick_msgs::msg::DetectionObservation>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::msg::DetectionObservation>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::msg::DetectionObservation>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__TRAITS_HPP_
