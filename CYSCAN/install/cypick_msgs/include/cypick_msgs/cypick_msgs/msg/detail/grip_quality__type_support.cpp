// generated from rosidl_typesupport_introspection_cpp/resource/idl__type_support.cpp.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#include "array"
#include "cstddef"
#include "string"
#include "vector"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "rosidl_typesupport_cpp/message_type_support.hpp"
#include "rosidl_typesupport_interface/macros.h"
#include "cypick_msgs/msg/detail/grip_quality__struct.hpp"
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

void GripQuality_init_function(
  void * message_memory, rosidl_runtime_cpp::MessageInitialization _init)
{
  new (message_memory) cypick_msgs::msg::GripQuality(_init);
}

void GripQuality_fini_function(void * message_memory)
{
  auto typed_message = static_cast<cypick_msgs::msg::GripQuality *>(message_memory);
  typed_message->~GripQuality();
}

static const ::rosidl_typesupport_introspection_cpp::MessageMember GripQuality_message_member_array[1] = {
  {
    "quality",  // name
    ::rosidl_typesupport_introspection_cpp::ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    nullptr,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs::msg::GripQuality, quality),  // bytes offset in struct
    nullptr,  // default value
    nullptr,  // size() function pointer
    nullptr,  // get_const(index) function pointer
    nullptr,  // get(index) function pointer
    nullptr,  // fetch(index, &value) function pointer
    nullptr,  // assign(index, value) function pointer
    nullptr  // resize(index) function pointer
  }
};

static const ::rosidl_typesupport_introspection_cpp::MessageMembers GripQuality_message_members = {
  "cypick_msgs::msg",  // message namespace
  "GripQuality",  // message name
  1,  // number of fields
  sizeof(cypick_msgs::msg::GripQuality),
  GripQuality_message_member_array,  // message members
  GripQuality_init_function,  // function to initialize message memory (memory has to be allocated)
  GripQuality_fini_function  // function to terminate message instance (will not free memory)
};

static const rosidl_message_type_support_t GripQuality_message_type_support_handle = {
  ::rosidl_typesupport_introspection_cpp::typesupport_identifier,
  &GripQuality_message_members,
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
get_message_type_support_handle<cypick_msgs::msg::GripQuality>()
{
  return &::cypick_msgs::msg::rosidl_typesupport_introspection_cpp::GripQuality_message_type_support_handle;
}

}  // namespace rosidl_typesupport_introspection_cpp

#ifdef __cplusplus
extern "C"
{
#endif

ROSIDL_TYPESUPPORT_INTROSPECTION_CPP_PUBLIC
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_cpp, cypick_msgs, msg, GripQuality)() {
  return &::cypick_msgs::msg::rosidl_typesupport_introspection_cpp::GripQuality_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif
