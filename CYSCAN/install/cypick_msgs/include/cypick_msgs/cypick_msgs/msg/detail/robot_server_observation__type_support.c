// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cypick_msgs/msg/detail/robot_server_observation__rosidl_typesupport_introspection_c.h"
#include "cypick_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cypick_msgs/msg/detail/robot_server_observation__functions.h"
#include "cypick_msgs/msg/detail/robot_server_observation__struct.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/header.h"
// Member `header`
#include "std_msgs/msg/detail/header__rosidl_typesupport_introspection_c.h"
// Member `target_pose`
#include "geometry_msgs/msg/pose_stamped.h"
// Member `target_pose`
#include "geometry_msgs/msg/detail/pose_stamped__rosidl_typesupport_introspection_c.h"
// Member `log`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cypick_msgs__msg__RobotServerObservation__init(message_memory);
}

void cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_fini_function(void * message_memory)
{
  cypick_msgs__msg__RobotServerObservation__fini(message_memory);
}

size_t cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__size_function__RobotServerObservation__log(
  const void * untyped_member)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return member->size;
}

const void * cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_const_function__RobotServerObservation__log(
  const void * untyped_member, size_t index)
{
  const rosidl_runtime_c__String__Sequence * member =
    (const rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void * cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_function__RobotServerObservation__log(
  void * untyped_member, size_t index)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  return &member->data[index];
}

void cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__fetch_function__RobotServerObservation__log(
  const void * untyped_member, size_t index, void * untyped_value)
{
  const rosidl_runtime_c__String * item =
    ((const rosidl_runtime_c__String *)
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_const_function__RobotServerObservation__log(untyped_member, index));
  rosidl_runtime_c__String * value =
    (rosidl_runtime_c__String *)(untyped_value);
  *value = *item;
}

void cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__assign_function__RobotServerObservation__log(
  void * untyped_member, size_t index, const void * untyped_value)
{
  rosidl_runtime_c__String * item =
    ((rosidl_runtime_c__String *)
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_function__RobotServerObservation__log(untyped_member, index));
  const rosidl_runtime_c__String * value =
    (const rosidl_runtime_c__String *)(untyped_value);
  *item = *value;
}

bool cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__resize_function__RobotServerObservation__log(
  void * untyped_member, size_t size)
{
  rosidl_runtime_c__String__Sequence * member =
    (rosidl_runtime_c__String__Sequence *)(untyped_member);
  rosidl_runtime_c__String__Sequence__fini(member);
  return rosidl_runtime_c__String__Sequence__init(member, size);
}

static rosidl_typesupport_introspection_c__MessageMember cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_member_array[4] = {
  {
    "header",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__msg__RobotServerObservation, header),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "target_pose",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_MESSAGE,  // type
    0,  // upper bound of string
    NULL,  // members of sub message (initialized later)
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__msg__RobotServerObservation, target_pose),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "target_pose_valid",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__msg__RobotServerObservation, target_pose_valid),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "log",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    true,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__msg__RobotServerObservation, log),  // bytes offset in struct
    NULL,  // default value
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__size_function__RobotServerObservation__log,  // size() function pointer
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_const_function__RobotServerObservation__log,  // get_const(index) function pointer
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__get_function__RobotServerObservation__log,  // get(index) function pointer
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__fetch_function__RobotServerObservation__log,  // fetch(index, &value) function pointer
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__assign_function__RobotServerObservation__log,  // assign(index, value) function pointer
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__resize_function__RobotServerObservation__log  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_members = {
  "cypick_msgs__msg",  // message namespace
  "RobotServerObservation",  // message name
  4,  // number of fields
  sizeof(cypick_msgs__msg__RobotServerObservation),
  cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_member_array,  // message members
  cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_init_function,  // function to initialize message memory (memory has to be allocated)
  cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_type_support_handle = {
  0,
  &cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cypick_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, msg, RobotServerObservation)() {
  cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_member_array[0].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, std_msgs, msg, Header)();
  cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_member_array[1].members_ =
    ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, geometry_msgs, msg, PoseStamped)();
  if (!cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_type_support_handle.typesupport_identifier) {
    cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cypick_msgs__msg__RobotServerObservation__rosidl_typesupport_introspection_c__RobotServerObservation_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif
