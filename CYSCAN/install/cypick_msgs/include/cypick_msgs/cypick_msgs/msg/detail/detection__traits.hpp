// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:msg/Detection.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION__TRAITS_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/msg/detail/detection__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__traits.hpp"

namespace cypick_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const Detection & msg,
  std::ostream & out)
{
  out << "{";
  // member: class_id
  {
    out << "class_id: ";
    rosidl_generator_traits::value_to_yaml(msg.class_id, out);
    out << ", ";
  }

  // member: confidence
  {
    out << "confidence: ";
    rosidl_generator_traits::value_to_yaml(msg.confidence, out);
    out << ", ";
  }

  // member: rect_x
  {
    out << "rect_x: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_x, out);
    out << ", ";
  }

  // member: rect_y
  {
    out << "rect_y: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_y, out);
    out << ", ";
  }

  // member: rect_width
  {
    out << "rect_width: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_width, out);
    out << ", ";
  }

  // member: rect_height
  {
    out << "rect_height: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_height, out);
    out << ", ";
  }

  // member: center_x
  {
    out << "center_x: ";
    rosidl_generator_traits::value_to_yaml(msg.center_x, out);
    out << ", ";
  }

  // member: center_y
  {
    out << "center_y: ";
    rosidl_generator_traits::value_to_yaml(msg.center_y, out);
    out << ", ";
  }

  // member: depth
  {
    out << "depth: ";
    rosidl_generator_traits::value_to_yaml(msg.depth, out);
    out << ", ";
  }

  // member: flatness_score
  {
    out << "flatness_score: ";
    rosidl_generator_traits::value_to_yaml(msg.flatness_score, out);
    out << ", ";
  }

  // member: normal_score
  {
    out << "normal_score: ";
    rosidl_generator_traits::value_to_yaml(msg.normal_score, out);
    out << ", ";
  }

  // member: base_x
  {
    out << "base_x: ";
    rosidl_generator_traits::value_to_yaml(msg.base_x, out);
    out << ", ";
  }

  // member: base_y
  {
    out << "base_y: ";
    rosidl_generator_traits::value_to_yaml(msg.base_y, out);
    out << ", ";
  }

  // member: base_z
  {
    out << "base_z: ";
    rosidl_generator_traits::value_to_yaml(msg.base_z, out);
    out << ", ";
  }

  // member: physical_width
  {
    out << "physical_width: ";
    rosidl_generator_traits::value_to_yaml(msg.physical_width, out);
    out << ", ";
  }

  // member: physical_height
  {
    out << "physical_height: ";
    rosidl_generator_traits::value_to_yaml(msg.physical_height, out);
    out << ", ";
  }

  // member: pose
  {
    out << "pose: ";
    to_flow_style_yaml(msg.pose, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const Detection & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: class_id
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "class_id: ";
    rosidl_generator_traits::value_to_yaml(msg.class_id, out);
    out << "\n";
  }

  // member: confidence
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "confidence: ";
    rosidl_generator_traits::value_to_yaml(msg.confidence, out);
    out << "\n";
  }

  // member: rect_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rect_x: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_x, out);
    out << "\n";
  }

  // member: rect_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rect_y: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_y, out);
    out << "\n";
  }

  // member: rect_width
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rect_width: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_width, out);
    out << "\n";
  }

  // member: rect_height
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "rect_height: ";
    rosidl_generator_traits::value_to_yaml(msg.rect_height, out);
    out << "\n";
  }

  // member: center_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_x: ";
    rosidl_generator_traits::value_to_yaml(msg.center_x, out);
    out << "\n";
  }

  // member: center_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "center_y: ";
    rosidl_generator_traits::value_to_yaml(msg.center_y, out);
    out << "\n";
  }

  // member: depth
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "depth: ";
    rosidl_generator_traits::value_to_yaml(msg.depth, out);
    out << "\n";
  }

  // member: flatness_score
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "flatness_score: ";
    rosidl_generator_traits::value_to_yaml(msg.flatness_score, out);
    out << "\n";
  }

  // member: normal_score
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "normal_score: ";
    rosidl_generator_traits::value_to_yaml(msg.normal_score, out);
    out << "\n";
  }

  // member: base_x
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "base_x: ";
    rosidl_generator_traits::value_to_yaml(msg.base_x, out);
    out << "\n";
  }

  // member: base_y
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "base_y: ";
    rosidl_generator_traits::value_to_yaml(msg.base_y, out);
    out << "\n";
  }

  // member: base_z
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "base_z: ";
    rosidl_generator_traits::value_to_yaml(msg.base_z, out);
    out << "\n";
  }

  // member: physical_width
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "physical_width: ";
    rosidl_generator_traits::value_to_yaml(msg.physical_width, out);
    out << "\n";
  }

  // member: physical_height
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "physical_height: ";
    rosidl_generator_traits::value_to_yaml(msg.physical_height, out);
    out << "\n";
  }

  // member: pose
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pose:\n";
    to_block_style_yaml(msg.pose, out, indentation + 2);
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const Detection & msg, bool use_flow_style = false)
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
  const cypick_msgs::msg::Detection & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::msg::Detection & msg)
{
  return cypick_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::msg::Detection>()
{
  return "cypick_msgs::msg::Detection";
}

template<>
inline const char * name<cypick_msgs::msg::Detection>()
{
  return "cypick_msgs/msg/Detection";
}

template<>
struct has_fixed_size<cypick_msgs::msg::Detection>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::msg::Detection>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::msg::Detection>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION__TRAITS_HPP_
