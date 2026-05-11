// generated from rosidl_generator_c/resource/idl__struct.h.em
// with input from cypick_msgs:msg/DetectionObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_H_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_H_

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
// Member 'detections'
#include "cypick_msgs/msg/detail/detection__struct.h"
// Member 'color_image'
#include "sensor_msgs/msg/detail/image__struct.h"
// Member 'depth_cloud'
#include "sensor_msgs/msg/detail/point_cloud2__struct.h"
// Member 'log'
#include "rosidl_runtime_c/string.h"

/// Struct defined in msg/DetectionObservation in the package cypick_msgs.
typedef struct cypick_msgs__msg__DetectionObservation
{
  std_msgs__msg__Header header;
  cypick_msgs__msg__Detection__Sequence detections;
  sensor_msgs__msg__Image color_image;
  sensor_msgs__msg__PointCloud2 depth_cloud;
  rosidl_runtime_c__String__Sequence log;
} cypick_msgs__msg__DetectionObservation;

// Struct for a sequence of cypick_msgs__msg__DetectionObservation.
typedef struct cypick_msgs__msg__DetectionObservation__Sequence
{
  cypick_msgs__msg__DetectionObservation * data;
  /// The number of valid items in data
  size_t size;
  /// The number of allocated items in data
  size_t capacity;
} cypick_msgs__msg__DetectionObservation__Sequence;

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_H_
