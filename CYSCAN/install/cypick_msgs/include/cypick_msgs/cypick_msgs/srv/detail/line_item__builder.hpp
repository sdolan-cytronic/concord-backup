// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:srv/LineItem.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__BUILDER_HPP_
#define CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/srv/detail/line_item__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_LineItem_Request_autobagger_mode
{
public:
  explicit Init_LineItem_Request_autobagger_mode(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::LineItem_Request autobagger_mode(::cypick_msgs::srv::LineItem_Request::_autobagger_mode_type arg)
  {
    msg_.autobagger_mode = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_zpl_data_base64
{
public:
  explicit Init_LineItem_Request_zpl_data_base64(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_autobagger_mode zpl_data_base64(::cypick_msgs::srv::LineItem_Request::_zpl_data_base64_type arg)
  {
    msg_.zpl_data_base64 = std::move(arg);
    return Init_LineItem_Request_autobagger_mode(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_tolerance_pct
{
public:
  explicit Init_LineItem_Request_tolerance_pct(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_zpl_data_base64 tolerance_pct(::cypick_msgs::srv::LineItem_Request::_tolerance_pct_type arg)
  {
    msg_.tolerance_pct = std::move(arg);
    return Init_LineItem_Request_zpl_data_base64(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_units
{
public:
  explicit Init_LineItem_Request_units(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_tolerance_pct units(::cypick_msgs::srv::LineItem_Request::_units_type arg)
  {
    msg_.units = std::move(arg);
    return Init_LineItem_Request_tolerance_pct(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_expected_length
{
public:
  explicit Init_LineItem_Request_expected_length(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_units expected_length(::cypick_msgs::srv::LineItem_Request::_expected_length_type arg)
  {
    msg_.expected_length = std::move(arg);
    return Init_LineItem_Request_units(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_expected_width
{
public:
  explicit Init_LineItem_Request_expected_width(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_expected_length expected_width(::cypick_msgs::srv::LineItem_Request::_expected_width_type arg)
  {
    msg_.expected_width = std::move(arg);
    return Init_LineItem_Request_expected_length(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_pick_total
{
public:
  explicit Init_LineItem_Request_pick_total(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_expected_width pick_total(::cypick_msgs::srv::LineItem_Request::_pick_total_type arg)
  {
    msg_.pick_total = std::move(arg);
    return Init_LineItem_Request_expected_width(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_pick_current
{
public:
  explicit Init_LineItem_Request_pick_current(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_pick_total pick_current(::cypick_msgs::srv::LineItem_Request::_pick_current_type arg)
  {
    msg_.pick_current = std::move(arg);
    return Init_LineItem_Request_pick_total(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_quantity
{
public:
  explicit Init_LineItem_Request_quantity(::cypick_msgs::srv::LineItem_Request & msg)
  : msg_(msg)
  {}
  Init_LineItem_Request_pick_current quantity(::cypick_msgs::srv::LineItem_Request::_quantity_type arg)
  {
    msg_.quantity = std::move(arg);
    return Init_LineItem_Request_pick_current(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

class Init_LineItem_Request_sku
{
public:
  Init_LineItem_Request_sku()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_LineItem_Request_quantity sku(::cypick_msgs::srv::LineItem_Request::_sku_type arg)
  {
    msg_.sku = std::move(arg);
    return Init_LineItem_Request_quantity(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::LineItem_Request>()
{
  return cypick_msgs::srv::builder::Init_LineItem_Request_sku();
}

}  // namespace cypick_msgs


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_LineItem_Response_message
{
public:
  explicit Init_LineItem_Response_message(::cypick_msgs::srv::LineItem_Response & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::LineItem_Response message(::cypick_msgs::srv::LineItem_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Response msg_;
};

class Init_LineItem_Response_success
{
public:
  Init_LineItem_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_LineItem_Response_message success(::cypick_msgs::srv::LineItem_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_LineItem_Response_message(msg_);
  }

private:
  ::cypick_msgs::srv::LineItem_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::LineItem_Response>()
{
  return cypick_msgs::srv::builder::Init_LineItem_Response_success();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__BUILDER_HPP_
