// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:msg/BestPickObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__STRUCT_H_
#define CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.h"
// Member 'log'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/BestPickObservation in the package cypick_msgs.
typedef struct cypick_msgs__msg__BestPickObservation
{
  std_msgs__msg__Header header;
  rosidl_runtime_c__String__Sequence log;
} cypick_msgs__msg__BestPickObservation;

// Struct for a sequence of cypick_msgs__msg__BestPickObservation.
typedef struct cypick_msgs__msg__BestPickObservation__Sequence
{
  cypick_msgs__msg__BestPickObservation * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__msg__BestPickObservation__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__STRUCT_H_
