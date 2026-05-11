// generated from rosidl_generator_cpp/resource/idl__traits.hpp.em
// with input from cypick_msgs:srv/LineItem.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__TRAITS_HPP_
#define CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__TRAITS_HPP_

#include <stdint.h>

#include <sstream>
#include <string>
#include <type_traits>

#include "cypick_msgs/srv/detail/line_item__struct.hpp"
#include "rosidl_runtime_cpp/traits.hpp"

namespace cypick_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const LineItem_Request & msg,
  std::ostream & out)
{
  out << "{";
  // member: sku
  {
    out << "sku: ";
    rosidl_generator_traits::value_to_yaml(msg.sku, out);
    out << ", ";
  }

  // member: quantity
  {
    out << "quantity: ";
    rosidl_generator_traits::value_to_yaml(msg.quantity, out);
    out << ", ";
  }

  // member: pick_current
  {
    out << "pick_current: ";
    rosidl_generator_traits::value_to_yaml(msg.pick_current, out);
    out << ", ";
  }

  // member: pick_total
  {
    out << "pick_total: ";
    rosidl_generator_traits::value_to_yaml(msg.pick_total, out);
    out << ", ";
  }

  // member: expected_width
  {
    out << "expected_width: ";
    rosidl_generator_traits::value_to_yaml(msg.expected_width, out);
    out << ", ";
  }

  // member: expected_length
  {
    out << "expected_length: ";
    rosidl_generator_traits::value_to_yaml(msg.expected_length, out);
    out << ", ";
  }

  // member: units
  {
    out << "units: ";
    rosidl_generator_traits::value_to_yaml(msg.units, out);
    out << ", ";
  }

  // member: tolerance_pct
  {
    out << "tolerance_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.tolerance_pct, out);
    out << ", ";
  }

  // member: zpl_data_base64
  {
    out << "zpl_data_base64: ";
    rosidl_generator_traits::value_to_yaml(msg.zpl_data_base64, out);
    out << ", ";
  }

  // member: autobagger_mode
  {
    out << "autobagger_mode: ";
    rosidl_generator_traits::value_to_yaml(msg.autobagger_mode, out);
  }
  out << "}";
}  // NOLINT(readability/fn_size)

inline void to_block_style_yaml(
  const LineItem_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  // member: sku
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "sku: ";
    rosidl_generator_traits::value_to_yaml(msg.sku, out);
    out << "\n";
  }

  // member: quantity
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "quantity: ";
    rosidl_generator_traits::value_to_yaml(msg.quantity, out);
    out << "\n";
  }

  // member: pick_current
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pick_current: ";
    rosidl_generator_traits::value_to_yaml(msg.pick_current, out);
    out << "\n";
  }

  // member: pick_total
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "pick_total: ";
    rosidl_generator_traits::value_to_yaml(msg.pick_total, out);
    out << "\n";
  }

  // member: expected_width
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "expected_width: ";
    rosidl_generator_traits::value_to_yaml(msg.expected_width, out);
    out << "\n";
  }

  // member: expected_length
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "expected_length: ";
    rosidl_generator_traits::value_to_yaml(msg.expected_length, out);
    out << "\n";
  }

  // member: units
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "units: ";
    rosidl_generator_traits::value_to_yaml(msg.units, out);
    out << "\n";
  }

  // member: tolerance_pct
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "tolerance_pct: ";
    rosidl_generator_traits::value_to_yaml(msg.tolerance_pct, out);
    out << "\n";
  }

  // member: zpl_data_base64
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "zpl_data_base64: ";
    rosidl_generator_traits::value_to_yaml(msg.zpl_data_base64, out);
    out << "\n";
  }

  // member: autobagger_mode
  {
    if (indentation > 0) {
      out << std::string(indentation, ' ');
    }
    out << "autobagger_mode: ";
    rosidl_generator_traits::value_to_yaml(msg.autobagger_mode, out);
    out << "\n";
  }
}  // NOLINT(readability/fn_size)

inline std::string to_yaml(const LineItem_Request & msg, bool use_flow_style = false)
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
  const cypick_msgs::srv::LineItem_Request & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::srv::LineItem_Request & msg)
{
  return cypick_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::srv::LineItem_Request>()
{
  return "cypick_msgs::srv::LineItem_Request";
}

template<>
inline const char * name<cypick_msgs::srv::LineItem_Request>()
{
  return "cypick_msgs/srv/LineItem_Request";
}

template<>
struct has_fixed_size<cypick_msgs::srv::LineItem_Request>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::srv::LineItem_Request>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::srv::LineItem_Request>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace cypick_msgs
{

namespace srv
{

inline void to_flow_style_yaml(
  const LineItem_Response & msg,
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
  const LineItem_Response & msg,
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

inline std::string to_yaml(const LineItem_Response & msg, bool use_flow_style = false)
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
  const cypick_msgs::srv::LineItem_Response & msg,
  std::ostream & out, size_t indentation = 0)
{
  cypick_msgs::srv::to_block_style_yaml(msg, out, indentation);
}

[[deprecated("use cypick_msgs::srv::to_yaml() instead")]]
inline std::string to_yaml(const cypick_msgs::srv::LineItem_Response & msg)
{
  return cypick_msgs::srv::to_yaml(msg);
}

template<>
inline const char * data_type<cypick_msgs::srv::LineItem_Response>()
{
  return "cypick_msgs::srv::LineItem_Response";
}

template<>
inline const char * name<cypick_msgs::srv::LineItem_Response>()
{
  return "cypick_msgs/srv/LineItem_Response";
}

template<>
struct has_fixed_size<cypick_msgs::srv::LineItem_Response>
  : std::integral_constant<bool, false> {};

template<>
struct has_bounded_size<cypick_msgs::srv::LineItem_Response>
  : std::integral_constant<bool, false> {};

template<>
struct is_message<cypick_msgs::srv::LineItem_Response>
  : std::true_type {};

}  // namespace rosidl_generator_traits

namespace rosidl_generator_traits
{

template<>
inline const char * data_type<cypick_msgs::srv::LineItem>()
{
  return "cypick_msgs::srv::LineItem";
}

template<>
inline const char * name<cypick_msgs::srv::LineItem>()
{
  return "cypick_msgs/srv/LineItem";
}

template<>
struct has_fixed_size<cypick_msgs::srv::LineItem>
  : std::integral_constant<
    bool,
    has_fixed_size<cypick_msgs::srv::LineItem_Request>::value &&
    has_fixed_size<cypick_msgs::srv::LineItem_Response>::value
  >
{
};

template<>
struct has_bounded_size<cypick_msgs::srv::LineItem>
  : std::integral_constant<
    bool,
    has_bounded_size<cypick_msgs::srv::LineItem_Request>::value &&
    has_bounded_size<cypick_msgs::srv::LineItem_Response>::value
  >
{
};

template<>
struct is_service<cypick_msgs::srv::LineItem>
  : std::true_type
{
};

template<>
struct is_service_request<cypick_msgs::srv::LineItem_Request>
  : std::true_type
{
};

template<>
struct is_service_response<cypick_msgs::srv::LineItem_Response>
  : std::true_type
{
};

}  // namespace rosidl_generator_traits

#endif  // CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__TRAITS_HPP_
