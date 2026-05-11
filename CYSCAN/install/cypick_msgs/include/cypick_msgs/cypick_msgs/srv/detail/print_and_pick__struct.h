// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:srv/PrintAndPick.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_H_
#define CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'zpl_data'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/PrintAndPick in the package cypick_msgs.
typedef struct cypick_msgs__srv__PrintAndPick_Request
{
  rosidl_runtime_c__String zpl_data;
} cypick_msgs__srv__PrintAndPick_Request;

// Struct for a sequence of cypick_msgs__srv__PrintAndPick_Request.
typedef struct cypick_msgs__srv__PrintAndPick_Request__Sequence
{
  cypick_msgs__srv__PrintAndPick_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__PrintAndPick_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
// already included above
// #include "rosidl_runtime_c/string.h"

/// Struct defined in srv/PrintAndPick in the package cypick_msgs.
typedef struct cypick_msgs__srv__PrintAndPick_Response
{
  bool success;
  rosidl_runtime_c__String message;
} cypick_msgs__srv__PrintAndPick_Response;

// Struct for a sequence of cypick_msgs__srv__PrintAndPick_Response.
typedef struct cypick_msgs__srv__PrintAndPick_Response__Sequence
{
  cypick_msgs__srv__PrintAndPick_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__PrintAndPick_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_H_
