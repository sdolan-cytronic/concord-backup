// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:srv/LineItem.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_H_
#define CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'sku'
// Member 'units'
// Member 'zpl_data_base64'
#include "rosidl_runtime_c/string.h"

/// Struct defined in srv/LineItem in the package cypick_msgs.
typedef struct cypick_msgs__srv__LineItem_Request
{
  rosidl_runtime_c__String sku;
  int32_t quantity;
  int32_t pick_current;
  int32_t pick_total;
  float expected_width;
  float expected_length;
  rosidl_runtime_c__String units;
  float tolerance_pct;
  /// base64 encoded label file (empty string if not provided)
  rosidl_runtime_c__String zpl_data_base64;
  bool autobagger_mode;
} cypick_msgs__srv__LineItem_Request;

// Struct for a sequence of cypick_msgs__srv__LineItem_Request.
typedef struct cypick_msgs__srv__LineItem_Request__Sequence
{
  cypick_msgs__srv__LineItem_Request * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__LineItem_Request__Sequence;


// Constants defined in the message

// Include directives for member types
// Member 'message'
// already included above
// #include "rosidl_runtime_c/string.h"

/// Struct defined in srv/LineItem in the package cypick_msgs.
typedef struct cypick_msgs__srv__LineItem_Response
{
  bool success;
  rosidl_runtime_c__String message;
} cypick_msgs__srv__LineItem_Response;

// Struct for a sequence of cypick_msgs__srv__LineItem_Response.
typedef struct cypick_msgs__srv__LineItem_Response__Sequence
{
  cypick_msgs__srv__LineItem_Response * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__srv__LineItem_Response__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_H_
