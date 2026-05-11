// generated from rosidl_generator_cpp/resource/idl__builder.hpp.em
// with input from cypick_msgs:srv/BestPick.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__BEST_PICK__BUILDER_HPP_
#define CYPICK_MSGS__SRV__DETAIL__BEST_PICK__BUILDER_HPP_

#include <algorithm>
#include <utility>

#include "cypick_msgs/srv/detail/best_pick__struct.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_BestPick_Request_units
{
public:
  explicit Init_BestPick_Request_units(::cypick_msgs::srv::BestPick_Request & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::BestPick_Request units(::cypick_msgs::srv::BestPick_Request::_units_type arg)
  {
    msg_.units = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Request msg_;
};

class Init_BestPick_Request_tolerance_pct
{
public:
  explicit Init_BestPick_Request_tolerance_pct(::cypick_msgs::srv::BestPick_Request & msg)
  : msg_(msg)
  {}
  Init_BestPick_Request_units tolerance_pct(::cypick_msgs::srv::BestPick_Request::_tolerance_pct_type arg)
  {
    msg_.tolerance_pct = std::move(arg);
    return Init_BestPick_Request_units(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Request msg_;
};

class Init_BestPick_Request_expected_length
{
public:
  explicit Init_BestPick_Request_expected_length(::cypick_msgs::srv::BestPick_Request & msg)
  : msg_(msg)
  {}
  Init_BestPick_Request_tolerance_pct expected_length(::cypick_msgs::srv::BestPick_Request::_expected_length_type arg)
  {
    msg_.expected_length = std::move(arg);
    return Init_BestPick_Request_tolerance_pct(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Request msg_;
};

class Init_BestPick_Request_expected_width
{
public:
  Init_BestPick_Request_expected_width()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BestPick_Request_expected_length expected_width(::cypick_msgs::srv::BestPick_Request::_expected_width_type arg)
  {
    msg_.expected_width = std::move(arg);
    return Init_BestPick_Request_expected_length(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Request msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::BestPick_Request>()
{
  return cypick_msgs::srv::builder::Init_BestPick_Request_expected_width();
}

}  // namespace cypick_msgs


namespace cypick_msgs
{

namespace srv
{

namespace builder
{

class Init_BestPick_Response_detection
{
public:
  explicit Init_BestPick_Response_detection(::cypick_msgs::srv::BestPick_Response & msg)
  : msg_(msg)
  {}
  ::cypick_msgs::srv::BestPick_Response detection(::cypick_msgs::srv::BestPick_Response::_detection_type arg)
  {
    msg_.detection = std::move(arg);
    return std::move(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Response msg_;
};

class Init_BestPick_Response_message
{
public:
  explicit Init_BestPick_Response_message(::cypick_msgs::srv::BestPick_Response & msg)
  : msg_(msg)
  {}
  Init_BestPick_Response_detection message(::cypick_msgs::srv::BestPick_Response::_message_type arg)
  {
    msg_.message = std::move(arg);
    return Init_BestPick_Response_detection(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Response msg_;
};

class Init_BestPick_Response_success
{
public:
  Init_BestPick_Response_success()
  : msg_(::rosidl_runtime_cpp::MessageInitialization::SKIP)
  {}
  Init_BestPick_Response_message success(::cypick_msgs::srv::BestPick_Response::_success_type arg)
  {
    msg_.success = std::move(arg);
    return Init_BestPick_Response_message(msg_);
  }

private:
  ::cypick_msgs::srv::BestPick_Response msg_;
};

}  // namespace builder

}  // namespace srv

template<typename MessageType>
auto build();

template<>
inline
auto build<::cypick_msgs::srv::BestPick_Response>()
{
  return cypick_msgs::srv::builder::Init_BestPick_Response_success();
}

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__BEST_PICK__BUILDER_HPP_
