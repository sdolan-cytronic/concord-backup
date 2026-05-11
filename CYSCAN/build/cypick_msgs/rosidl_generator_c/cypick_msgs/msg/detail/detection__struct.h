// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:msg/Detection.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_H_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>


// Constants defined in the message

// Include directives for member types
// Member 'class_id'
#include "rosidl_runtime_c/string.h"
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.h"

/// Struct defined in msg/Detection in the package cypick_msgs.
/**
  *  Detection message for detected objects with full 6DOF pose
  * added class_id
 */
typedef struct cypick_msgs__msg__Detection
{
  rosidl_runtime_c__String class_id;
  /// Confidence score from inference model
  float confidence;
  /// Bounding box in image coordinates (pixels)
  /// Top-left corner x
  int32_t rect_x;
  /// Top-left corner y
  int32_t rect_y;
  /// Width in pixels
  int32_t rect_width;
  /// Height in pixels
  int32_t rect_height;
  /// Center point in image coordinates (pixels)
  float center_x;
  float center_y;
  /// Depth at center point (meters)
  float depth;
  /// surface stats for suction picking
  float flatness_score;
  float normal_score;
  /// 3D position in base_link frame (meters)
  float base_x;
  float base_y;
  float base_z;
  /// Physical dimensions of object (meters)
  float physical_width;
  float physical_height;
  /// Full 6DOF pose in base_link frame
  /// Position: centroid of fitted plane
  /// Orientation: z-axis aligned with surface normal
  geometry_msgs__msg__Pose pose;
} cypick_msgs__msg__Detection;

// Struct for a sequence of cypick_msgs__msg__Detection.
typedef struct cypick_msgs__msg__Detection__Sequence
{
  cypick_msgs__msg__Detection * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__msg__Detection__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_H_
