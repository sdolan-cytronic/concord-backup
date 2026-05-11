// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cypick_msgs/msg/detail/grip_quality__rosidl_typesupport_introspection_c.h"
#include "cypick_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cypick_msgs/msg/detail/grip_quality__functions.h"
#include "cypick_msgs/msg/detail/grip_quality__struct.h"


#ifdef __cplusplus
extern "C"
{
#endif

void cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cypick_msgs__msg__GripQuality__init(message_memory);
}

void cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_fini_function(void * message_memory)
{
  cypick_msgs__msg__GripQuality__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_member_array[1] = {
  {
    "quality",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_UINT8,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__msg__GripQuality, quality),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_members = {
  "cypick_msgs__msg",  // message namespace
  "GripQuality",  // message name
  1,  // number of fields
  sizeof(cypick_msgs__msg__GripQuality),
  cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_member_array,  // message members
  cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_init_function,  // function to initialize message memory (memory has to be allocated)
  cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_type_support_handle = {
  0,
  &cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cypick_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, msg, GripQuality)() {
  if (!cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_type_support_handle.typesupport_identifier) {
    cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cypick_msgs__msg__GripQuality__rosidl_typesupport_introspection_c__GripQuality_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
