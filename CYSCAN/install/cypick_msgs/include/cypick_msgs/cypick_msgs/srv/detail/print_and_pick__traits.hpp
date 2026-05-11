// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:srv/PrintAndPick.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__TRAITS_HPP_
#define CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/srv/detail/print_and_pick__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cypick_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const PrintAndPick_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: zpl_data
  {
    out << "zpl_data: ";
    rosidl_generator_traits::value_to_yaml(msg.zpl_data, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PrintAndPick_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: zpl_data
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "zpl_data: ";
    rosidl_generator_traits::value_to_yaml(msg.zpl_data, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PrintAndPick_Request & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace cypick_msgs

namespace rosidl_generator_traits
{

[[deprecated("use cypick_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const cypick_msgs::srv::PrintAndPick_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::srv::PrintAndPick_Request & msg)
{
  return cypick_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::srv::PrintAndPick_Request>()
{
  return "cypick_msgs::srv::PrintAndPick_Request";
}

template<>
inline const char * name<cypick_msgs::srv::PrintAndPick_Request>()
{
  return "cypick_msgs/srv/PrintAndPick_Request";
}

template<>
struct has_fixed_size<cypick_msgs::srv::PrintAndPick_Request>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::srv::PrintAndPick_Request>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::srv::PrintAndPick_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace cypick_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const PrintAndPick_Response & msg,
  std::ostream & out)
{
  out << "{";
  // member: success
  {
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << ", ";
  }

  // member: message
  {
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const PrintAndPick_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: success
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "success: ";
    rosidl_generator_traits::value_to_yaml(msg.success, out);
    out << "\n";
  }

  // member: message
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "message: ";
    rosidl_generator_traits::value_to_yaml(msg.message, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const PrintAndPick_Response & msg, bool use_flow_style = false)
{
  std::ostringstream out;
  if (use_flow_style) {
    to_flow_style_yaml(msg, out);
  } else {
    to_block_style_yaml(msg, out);
  }
  return out.str();
}

}  // namespace srv

}  // namespace cypick_msgs

namespace rosidl_generator_traits
{

[[deprecated("use cypick_msgs::srv::to_block_style_yaml() instead")]]
inline void to_yaml(
  const cypick_msgs::srv::PrintAndPick_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::srv::PrintAndPick_Response & msg)
{
  return cypick_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::srv::PrintAndPick_Response>()
{
  return "cypick_msgs::srv::PrintAndPick_Response";
}

template<>
inline const char * name<cypick_msgs::srv::PrintAndPick_Response>()
{
  return "cypick_msgs/srv/PrintAndPick_Response";
}

template<>
struct has_fixed_size<cypick_msgs::srv::PrintAndPick_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::srv::PrintAndPick_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::srv::PrintAndPick_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<cypick_msgs::srv::PrintAndPick>()
{
  return "cypick_msgs::srv::PrintAndPick";
}

template<>
inline const char * name<cypick_msgs::srv::PrintAndPick>()
{
  return "cypick_msgs/srv/PrintAndPick";
}

template<>
struct has_fixed_size<cypick_msgs::srv::PrintAndPick>
  : std::integral_constant<
    bool,
    has_fixed_size<cypick_msgs::srv::PrintAndPick_Request>::value &&
    has_fixed_size<cypick_msgs::srv::PrintAndPick_Response>::value
  >
{
};

template<>
struct has_bounded_size<cypick_msgs::srv::PrintAndPick>
  : std::integral_constant<
    bool,
    has_bounded_size<cypick_msgs::srv::PrintAndPick_Request>::value &&
    has_bounded_size<cypick_msgs::srv::PrintAndPick_Response>::value
  >
{
};

template<>
struct is_service<cypick_msgs::srv::PrintAndPick>
  : std::true_type
{
};

template<>
struct is_service_request<cypick_msgs::srv::PrintAndPick_Request>
  : std::true_type
{
};

template<>
struct is_service_response<cypick_msgs::srv::PrintAndPick_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__TRAITS_HPP_
