// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_H_
#define CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

/// Constant 'NO_GRIP'.
enum
{
  cypick_msgs__msg__GripQuality__NO_GRIP = 0
};

/// Constant 'PARTIAL_GRIP'.
enum
{
  cypick_msgs__msg__GripQuality__PARTIAL_GRIP = 1
};

/// Constant 'GOOD_GRIP'.
enum
{
  cypick_msgs__msg__GripQuality__GOOD_GRIP = 3
};

/// Struct defined in msg/GripQuality in the package cypick_msgs.
/**
  * File: Grip_Quality.msg
 */
typedef struct cypick_msgs__msg__GripQuality
{
  uint8_t quality;
} cypick_msgs__msg__GripQuality;

// Struct for a sequence of cypick_msgs__msg__GripQuality.
typedef struct cypick_msgs__msg__GripQuality__Sequence
{
  cypick_msgs__msg__GripQuality * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__msg__GripQuality__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_H_
