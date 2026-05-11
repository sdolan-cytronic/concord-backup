// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cypick_msgs:msg/BestPickObservation.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cypick_msgs/msg/detail/best_pick_observation__struct.hpp"
#include "rosidl_typesupport_introspection_cpp/field_types.hpp"
#include "rosidl_typesupport_introspection_cpp/identifier.hpp"
#include "rosidl_typesupport_introspection_cpp/message_introspection.hpp"
#include "rosidl_typesupport_introspection_cpp/message_type_support_decl.hpp"
#include "rosidl_typesupport_introspection_cpp/visibility_control.h"

namespace cypick_msgs
{

namespace msg
{

namespace rosidl_typesupport_introspection_cpp
{

void BestPickObservation_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cypick_msgs::msg::BestPickObservation(_init);
}

void BestPickObservation_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cypick_msgs::msg::BestPickObservation *>(message_memory);
  typed_message->~BestPickObservation();
}

size_t size_function__BestPickObservation__log(const void * untyped_member)
{
  const auto * member = reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return member->size();
}

const void * get_const_function__BestPickObservation__log(const void * untyped_member, size_t index)
{
  const auto & member =
    *reinterpret_cast<const std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void * get_function__BestPickObservation__log(void * untyped_member, size_t index)
{
  auto & member =
    *reinterpret_cast<std::vector<std::string> *>(untyped_member);
  return &member[index];
}

void fetch_function__BestPickObservation__log(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const auto & item = *reinterpret_cast<const std::string *>(
    get_const_function__BestPickObservation__log(untyped_member, index));
  auto & value = *reinterpret_cast<std::string *>(untyped_value);
  value = item;
}

void assign_function__BestPickObservation__log(
  void * untyped_member, size_t index, const void * untyped_value)
{
  auto & item = *reinterpret_cast<std::string *>(
    get_function__BestPickObservation__log(untyped_member, index));
  const auto & value = *reinterpret_cast<const std::string *>(untyped_value);
  item = value;
}

void resize_function__BestPickObservation__log(void * untyped_member, size_t size)
{
  auto * member =
    reinterpret_cast<std::vector<std::string> *>(untyped_member);
  member->resize(size);
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember BestPickObservation_message_member_array[2] = {
  {
    "header",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    ::rosidl_typesupport_introspection_cpp::get_message_type_support_handle<std_msgs::msg::Header>(),  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs::msg::BestPickObservation, header),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  },
  {
    "log",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs::msg::BestPickObservation, log),  // bytes offset in struct
    nullptr,  // default value
    size_function__BestPickObservation__log,  // size() function pointer
    get_const_function__BestPickObservation__log,  // get_const(index) function pointer
    get_function__BestPickObservation__log,  // get(index) function pointer
    fetch_function__BestPickObservation__log,  // fetch(index, &value) function pointer
    assign_function__BestPickObservation__log,  // assign(index, value) function pointer
    resize_function__BestPickObservation__log  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers BestPickObservation_message_members = {
  "cypick_msgs::msg",  // message namespace
  "BestPickObservation",  // message name
  2,  // number of fields
  sizeof(cypick_msgs::msg::BestPickObservation),
  BestPickObservation_message_member_array,  // message members
  BestPickObservation_init_function,  // function to initialize message memory (memory has to be allocated)
  BestPickObservation_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t BestPickObservation_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &BestPickObservation_message_members,
  get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_introspection_cpp

}  // namespace msg

}  // namespace cypick_msgs


namespace rosidl_typesupport_introspection_cpp
{

template<>
ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
get_message_type_support_handle<cypick_msgs::msg::BestPickObservation>()
{
  return &::cypick_msgs::msg::rosidl_typesupport_introspection_cpp::BestPickObservation_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cypick_msgs, msg, BestPickObservation)() {
  return &::cypick_msgs::msg::rosidl_typesupport_introspection_cpp::BestPickObservation_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
