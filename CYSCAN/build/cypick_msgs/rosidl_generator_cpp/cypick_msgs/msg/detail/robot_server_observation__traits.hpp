// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__TRAITS_HPP_
#define CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/msg/detail/robot_server_observation__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__traits.hpp"
// Member 'target_pose'
#include "geometry_msgs/msg/detail/pose_stamped__traits.hpp"

namespace cypick_msgs
{

namespace msg
{

inline void to_flow_style_yaml(
  const RobotServerObservation & msg,
  std::ostream & out)
{
  out << "{";
  // member: header
  {
    out << "header: ";
    to_flow_style_yaml(msg.header, out);
    out << ", ";
  }

  // member: target_pose
  {
    out << "target_pose: ";
    to_flow_style_yaml(msg.target_pose, out);
    out << ", ";
  }

  // member: target_pose_valid
  {
    out << "target_pose_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.target_pose_valid, out);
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
  const RobotServerObservation & msg,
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

  // member: target_pose
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_pose:\n";
    to_block_style_yaml(msg.target_pose, out, indentation + 2);
  }

  // member: target_pose_valid
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "target_pose_valid: ";
    rosidl_generator_traits::value_to_yaml(msg.target_pose_valid, out);
    out << "\n";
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

inline std::string to_yaml(const RobotServerObservation & msg, bool use_flow_style = false)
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
  const cypick_msgs::msg::RobotServerObservation & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::msg::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::msg::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::msg::RobotServerObservation & msg)
{
  return cypick_msgs::msg::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::msg::RobotServerObservation>()
{
  return "cypick_msgs::msg::RobotServerObservation";
}

template<>
inline const char * name<cypick_msgs::msg::RobotServerObservation>()
{
  return "cypick_msgs/msg/RobotServerObservation";
}

template<>
struct has_fixed_size<cypick_msgs::msg::RobotServerObservation>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::msg::RobotServerObservation>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::msg::RobotServerObservation>
  : std::true_type {};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__TRAITS_HPP_
