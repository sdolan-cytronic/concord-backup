// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:srv/SetZPLData.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__BUILDER_HPP_
#define CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/srv/detail/set_zpl_data__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_SetZPLData_Request_zpl_data
{
public:
  Init_SetZPLData_Request_zpl_data()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  ::cypick_msgs::srv::SetZPLData_Request zpl_data(::cypick_msgs::srv::SetZPLData_Request::_zpl_data_type arg)
  {
    msg_.zpl_data = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::SetZPLData_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::SetZPLData_Request>()
{
  return cypick_msgs::srv::builder::Init_SetZPLData_Request_zpl_data();
}

}  // namespace cypick_msgs


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_SetZPLData_Response_message
{
public:
  explicit Init_SetZPLData_Response_message(::cypick_msgs::srv::SetZPLData_Response & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::SetZPLData_Response message(::cypick_msgs::srv::SetZPLData_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::SetZPLData_Response msg_;
};

class Init_SetZPLData_Response_success
{
public:
  Init_SetZPLData_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_SetZPLData_Response_message success(::cypick_msgs::srv::SetZPLData_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_SetZPLData_Response_message(msg_);
  }

private:
  ::cypick_msgs::srv::SetZPLData_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::SetZPLData_Response>()
{
  return cypick_msgs::srv::builder::Init_SetZPLData_Response_success();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__BUILDER_HPP_
