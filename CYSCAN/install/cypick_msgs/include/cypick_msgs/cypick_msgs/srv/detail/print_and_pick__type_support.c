// generated from rosidl_typesupport_introspection_c/resource/idl__type_support.c.em
// with input from cypick_msgs:srv/PrintAndPick.idl
// generated code does not contain a copyright notice

#include <stddef.h>
#include "cypick_msgs/srv/detail/print_and_pick__rosidl_typesupport_introspection_c.h"
#include "cypick_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
#include "rosidl_typesupport_introspection_c/field_types.h"
#include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/message_introspection.h"
#include "cypick_msgs/srv/detail/print_and_pick__functions.h"
#include "cypick_msgs/srv/detail/print_and_pick__struct.h"


// Include directives for member types
// Member `zpl_data`
#include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cypick_msgs__srv__PrintAndPick_Request__init(message_memory);
}

void cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_fini_function(void * message_memory)
{
  cypick_msgs__srv__PrintAndPick_Request__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_member_array[1] = {
  {
    "zpl_data",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__srv__PrintAndPick_Request, zpl_data),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_members = {
  "cypick_msgs__srv",  // message namespace
  "PrintAndPick_Request",  // message name
  1,  // number of fields
  sizeof(cypick_msgs__srv__PrintAndPick_Request),
  cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_member_array,  // message members
  cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_init_function,  // function to initialize message memory (memory has to be allocated)
  cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_type_support_handle = {
  0,
  &cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cypick_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Request)() {
  if (!cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_type_support_handle.typesupport_identifier) {
    cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cypick_msgs__srv__PrintAndPick_Request__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

// already included above
// #include <stddef.h>
// already included above
// #include "cypick_msgs/srv/detail/print_and_pick__rosidl_typesupport_introspection_c.h"
// already included above
// #include "cypick_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "rosidl_typesupport_introspection_c/field_types.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
// already included above
// #include "rosidl_typesupport_introspection_c/message_introspection.h"
// already included above
// #include "cypick_msgs/srv/detail/print_and_pick__functions.h"
// already included above
// #include "cypick_msgs/srv/detail/print_and_pick__struct.h"


// Include directives for member types
// Member `message`
// already included above
// #include "rosidl_runtime_c/string_functions.h"

#ifdef __cplusplus
extern "C"
{
#endif

void cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_init_function(
  void * message_memory, enum rosidl_runtime_c__message_initialization _init)
{
  // TODO(karsten1987): initializers are not yet implemented for typesupport c
  // see https://github.com/ros2/ros2/issues/397
  (void) _init;
  cypick_msgs__srv__PrintAndPick_Response__init(message_memory);
}

void cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_fini_function(void * message_memory)
{
  cypick_msgs__srv__PrintAndPick_Response__fini(message_memory);
}

static rosidl_typesupport_introspection_c__MessageMember cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_member_array[2] = {
  {
    "success",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_BOOLEAN,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__srv__PrintAndPick_Response, success),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  },
  {
    "message",  // name
    rosidl_typesupport_introspection_c__ROS_TYPE_STRING,  // type
    0,  // upper bound of string
    NULL,  // members of sub message
    false,  // is array
    0,  // array size
    false,  // is upper bound
    offsetof(cypick_msgs__srv__PrintAndPick_Response, message),  // bytes offset in struct
    NULL,  // default value
    NULL,  // size() function pointer
    NULL,  // get_const(index) function pointer
    NULL,  // get(index) function pointer
    NULL,  // fetch(index, &value) function pointer
    NULL,  // assign(index, value) function pointer
    NULL  // resize(index) function pointer
  }
};

static const rosidl_typesupport_introspection_c__MessageMembers cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_members = {
  "cypick_msgs__srv",  // message namespace
  "PrintAndPick_Response",  // message name
  2,  // number of fields
  sizeof(cypick_msgs__srv__PrintAndPick_Response),
  cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_member_array,  // message members
  cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_init_function,  // function to initialize message memory (memory has to be allocated)
  cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_fini_function  // function to terminate message instance (will not free memory)
};

// this is not const since it must be initialized on first access
// since C does not allow non-integral compile-time constants
static rosidl_message_type_support_t cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_type_support_handle = {
  0,
  &cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_members,
  get_message_typesupport_handle_function,
};

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cypick_msgs
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Response)() {
  if (!cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_type_support_handle.typesupport_identifier) {
    cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  return &cypick_msgs__srv__PrintAndPick_Response__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_type_support_handle;
}
#ifdef __cplusplus
}
#endif

#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "cypick_msgs/msg/rosidl_typesupport_introspection_c__visibility_control.h"
// already included above
// #include "cypick_msgs/srv/detail/print_and_pick__rosidl_typesupport_introspection_c.h"
// already included above
// #include "rosidl_typesupport_introspection_c/identifier.h"
#include "rosidl_typesupport_introspection_c/service_introspection.h"

// this is intentionally not const to allow initialization later to prevent an initialization race
static rosidl_typesupport_introspection_c__ServiceMembers cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_members = {
  "cypick_msgs__srv",  // service namespace
  "PrintAndPick",  // service name
  // these two fields are initialized below on the first access
  NULL,  // request message
  // cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_Request_message_type_support_handle,
  NULL  // response message
  // cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_Response_message_type_support_handle
};

static rosidl_service_type_support_t cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_type_support_handle = {
  0,
  &cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_members,
  get_service_typesupport_handle_function,
};

// Forward declaration of request/response type support functions
const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Request)();

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Response)();

ROSIDL_TYPESUPPORT_INTROSPECTION_C_EXPORT_cypick_msgs
const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick)() {
  if (!cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_type_support_handle.typesupport_identifier) {
    cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_type_support_handle.typesupport_identifier =
      rosidl_typesupport_introspection_c__identifier;
  }
  rosidl_typesupport_introspection_c__ServiceMembers * service_members =
    (rosidl_typesupport_introspection_c__ServiceMembers *)cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_type_support_handle.data;

  if (!service_members->request_members_) {
    service_members->request_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Request)()->data;
  }
  if (!service_members->response_members_) {
    service_members->response_members_ =
      (const rosidl_typesupport_introspection_c__MessageMembers *)
      ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, PrintAndPick_Response)()->data;
  }

  return &cypick_msgs__srv__detail__print_and_pick__rosidl_typesupport_introspection_c__PrintAndPick_service_type_support_handle;
}
