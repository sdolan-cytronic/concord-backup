// generated from rosidl_typesupport_c/resource/idl__type_support.cpp.em
// with input from cypick_msgs:srv/BestPick.idl
// generated code does not contain a copyright notice

#include "cstddef"
#include "rosidl_runtime_c/message_type_support_struct.h"
#include "cypick_msgs/srv/detail/best_pick__struct.h"
#include "cypick_msgs/srv/detail/best_pick__type_support.h"
#include "rosidl_typesupport_c/identifier.h"
#include "rosidl_typesupport_c/message_type_support_dispatch.h"
#include "rosidl_typesupport_c/type_support_map.h"
#include "rosidl_typesupport_c/visibility_control.h"
#include "rosidl_typesupport_interface/macros.h"

namespace cypick_msgs
{

namespace srv
{

namespace rosidl_typesupport_c
{

typedef struct _BestPick_Request_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _BestPick_Request_type_support_ids_t;

static const _BestPick_Request_type_support_ids_t _BestPick_Request_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _BestPick_Request_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _BestPick_Request_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _BestPick_Request_type_support_symbol_names_t _BestPick_Request_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, cypick_msgs, srv, BestPick_Request)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, BestPick_Request)),
  }
};

typedef struct _BestPick_Request_type_support_data_t
{
  void * data[2];
} _BestPick_Request_type_support_data_t;

static _BestPick_Request_type_support_data_t _BestPick_Request_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _BestPick_Request_message_typesupport_map = {
  2,
  "cypick_msgs",
  &_BestPick_Request_message_typesupport_ids.typesupport_identifier[0],
  &_BestPick_Request_message_typesupport_symbol_names.symbol_name[0],
  &_BestPick_Request_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t BestPick_Request_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_BestPick_Request_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace srv

}  // namespace cypick_msgs

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, cypick_msgs, srv, BestPick_Request)() {
  return &::cypick_msgs::srv::rosidl_typesupport_c::BestPick_Request_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
// already included above
// #include "rosidl_runtime_c/message_type_support_struct.h"
// already included above
// #include "cypick_msgs/srv/detail/best_pick__struct.h"
// already included above
// #include "cypick_msgs/srv/detail/best_pick__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
// already included above
// #include "rosidl_typesupport_c/message_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_c/visibility_control.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace cypick_msgs
{

namespace srv
{

namespace rosidl_typesupport_c
{

typedef struct _BestPick_Response_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _BestPick_Response_type_support_ids_t;

static const _BestPick_Response_type_support_ids_t _BestPick_Response_message_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _BestPick_Response_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _BestPick_Response_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _BestPick_Response_type_support_symbol_names_t _BestPick_Response_message_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, cypick_msgs, srv, BestPick_Response)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, BestPick_Response)),
  }
};

typedef struct _BestPick_Response_type_support_data_t
{
  void * data[2];
} _BestPick_Response_type_support_data_t;

static _BestPick_Response_type_support_data_t _BestPick_Response_message_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _BestPick_Response_message_typesupport_map = {
  2,
  "cypick_msgs",
  &_BestPick_Response_message_typesupport_ids.typesupport_identifier[0],
  &_BestPick_Response_message_typesupport_symbol_names.symbol_name[0],
  &_BestPick_Response_message_typesupport_data.data[0],
};

static const rosidl_message_type_support_t BestPick_Response_message_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_BestPick_Response_message_typesupport_map),
  rosidl_typesupport_c__get_message_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace srv

}  // namespace cypick_msgs

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_message_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__MESSAGE_SYMBOL_NAME(rosidl_typesupport_c, cypick_msgs, srv, BestPick_Response)() {
  return &::cypick_msgs::srv::rosidl_typesupport_c::BestPick_Response_message_type_support_handle;
}

#ifdef __cplusplus
}
#endif

// already included above
// #include "cstddef"
#include "rosidl_runtime_c/service_type_support_struct.h"
// already included above
// #include "cypick_msgs/srv/detail/best_pick__type_support.h"
// already included above
// #include "rosidl_typesupport_c/identifier.h"
#include "rosidl_typesupport_c/service_type_support_dispatch.h"
// already included above
// #include "rosidl_typesupport_c/type_support_map.h"
// already included above
// #include "rosidl_typesupport_interface/macros.h"

namespace cypick_msgs
{

namespace srv
{

namespace rosidl_typesupport_c
{

typedef struct _BestPick_type_support_ids_t
{
  const char * typesupport_identifier[2];
} _BestPick_type_support_ids_t;

static const _BestPick_type_support_ids_t _BestPick_service_typesupport_ids = {
  {
    "rosidl_typesupport_fastrtps_c",  // ::rosidl_typesupport_fastrtps_c::typesupport_identifier,
    "rosidl_typesupport_introspection_c",  // ::rosidl_typesupport_introspection_c::typesupport_identifier,
  }
};

typedef struct _BestPick_type_support_symbol_names_t
{
  const char * symbol_name[2];
} _BestPick_type_support_symbol_names_t;

#define STRINGIFY_(s) #s
#define STRINGIFY(s) STRINGIFY_(s)

static const _BestPick_type_support_symbol_names_t _BestPick_service_typesupport_symbol_names = {
  {
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_fastrtps_c, cypick_msgs, srv, BestPick)),
    STRINGIFY(ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_introspection_c, cypick_msgs, srv, BestPick)),
  }
};

typedef struct _BestPick_type_support_data_t
{
  void * data[2];
} _BestPick_type_support_data_t;

static _BestPick_type_support_data_t _BestPick_service_typesupport_data = {
  {
    0,  // will store the shared library later
    0,  // will store the shared library later
  }
};

static const type_support_map_t _BestPick_service_typesupport_map = {
  2,
  "cypick_msgs",
  &_BestPick_service_typesupport_ids.typesupport_identifier[0],
  &_BestPick_service_typesupport_symbol_names.symbol_name[0],
  &_BestPick_service_typesupport_data.data[0],
};

static const rosidl_service_type_support_t BestPick_service_type_support_handle = {
  rosidl_typesupport_c__typesupport_identifier,
  reinterpret_cast<const type_support_map_t *>(&_BestPick_service_typesupport_map),
  rosidl_typesupport_c__get_service_typesupport_handle_function,
};

}  // namespace rosidl_typesupport_c

}  // namespace srv

}  // namespace cypick_msgs

#ifdef __cplusplus
extern "C"
{
#endif

const rosidl_service_type_support_t *
ROSIDL_TYPESUPPORT_INTERFACE__SERVICE_SYMBOL_NAME(rosidl_typesupport_c, cypick_msgs, srv, BestPick)() {
  return &::cypick_msgs::srv::rosidl_typesupport_c::BestPick_service_type_support_handle;
}

#ifdef __cplusplus
}
#endif
