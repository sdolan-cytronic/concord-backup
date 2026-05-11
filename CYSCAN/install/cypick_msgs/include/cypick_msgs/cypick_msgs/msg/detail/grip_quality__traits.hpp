// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__TRAITS_HPP_
#define CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/msg/detail/grip_quality__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cypick_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const GripQuality & msg,
  std::ostream & out)
{
  out << "{";
  // member: quality
  {
    out << "quality: ";
    rosidl_generator_traits::value_to_yaml(msg.quality, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const GripQuality & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: quality
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "quality: ";
    rosidl_generator_traits::value_to_yaml(msg.quality, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const GripQuality & msg, bool use_flow_style = false)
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
  const cypick_msgs::msg::GripQuality & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::msg::GripQuality & msg)
{
  return cypick_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::msg::GripQuality>()
{
  return "cypick_msgs::msg::GripQuality";
}

template<>
inline const char * name<cypick_msgs::msg::GripQuality>()
{
  return "cypick_msgs/msg/GripQuality";
}

template<>
struct has_fixed_size<cypick_msgs::msg::GripQuality>
  : std::integral_constant<bool, true> {};

template<>
struct has_bounded_size<cypick_msgs::msg::GripQuality>
  : std::integral_constant<bool, true> {};

template<>
struct is_message<cypick_msgs::msg::GripQuality>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__TRAITS_HPP_
