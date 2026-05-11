// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:srv/BestPick.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__BEST_PICK__STRUCT_H_
#define CYPICK_MSGS__SRV__DETAIL__BEST_PICK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'units'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/BestPick in the package cypick_msgs.
typedef struct cypick_msgs__srv__BestPick_Request
{
  float expected_width;
  float expected_length;
  float tolerance_pct;
  /// "mm", "in", or "m"
  rosidl_runtime_c__String units;
} cypick_msgs__srv__BestPick_Request;

// Struct for a sequence of cypick_msgs__srv__BestPick_Request.
typedef struct cypick_msgs__srv__BestPick_Request__Sequence
{
  cypick_msgs__srv__BestPick_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__BestPick_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
// already included above
// #include "rosidl_runtime_c/string.h"
// Member 'detection'
#include "cypick_msgs/msg/detail/detection__struct.h"

/// Struct defined in srv/BestPick in the package cypick_msgs.
typedef struct cypick_msgs__srv__BestPick_Response
{
  bool success;
  rosidl_runtime_c__String message;
  cypick_msgs__msg__Detection detection;
} cypick_msgs__srv__BestPick_Response;

// Struct for a sequence of cypick_msgs__srv__BestPick_Response.
typedef struct cypick_msgs__srv__BestPick_Response__Sequence
{
  cypick_msgs__srv__BestPick_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__BestPick_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__SRV__DETAIL__BEST_PICK__STRUCT_H_
