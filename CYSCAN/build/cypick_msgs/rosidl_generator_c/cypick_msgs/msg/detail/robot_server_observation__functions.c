// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice
#include "cypick_msgs/msg/detail/robot_server_observation__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `target_pose`
#include "geometry_msgs/msg/detail/pose_stamped__functions.h"
// Member `log`
#include "rosidl_runtime_c/string_functions.h"

bool
cypick_msgs__msg__RobotServerObservation__init(cypick_msgs__msg__RobotServerObservation * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    cypick_msgs__msg__RobotServerObservation__fini(msg);
    return false;
  }
  // target_pose
  if (!geometry_msgs__msg__PoseStamped__init(&msg->target_pose)) {
    cypick_msgs__msg__RobotServerObservation__fini(msg);
    return false;
  }
  // target_pose_valid
  // log
  if (!rosidl_runtime_c__String__Sequence__init(&msg->log, 0)) {
    cypick_msgs__msg__RobotServerObservation__fini(msg);
    return false;
  }
  return true;
}

void
cypick_msgs__msg__RobotServerObservation__fini(cypick_msgs__msg__RobotServerObservation * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // target_pose
  geometry_msgs__msg__PoseStamped__fini(&msg->target_pose);
  // target_pose_valid
  // log
  rosidl_runtime_c__String__Sequence__fini(&msg->log);
}

bool
cypick_msgs__msg__RobotServerObservation__are_equal(const cypick_msgs__msg__RobotServerObservation * lhs, const cypick_msgs__msg__RobotServerObservation * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__are_equal(
      &(lhs->header), &(rhs->header)))
  {
    return false;
  }
  // target_pose
  if (!geometry_msgs__msg__PoseStamped__are_equal(
      &(lhs->target_pose), &(rhs->target_pose)))
  {
    return false;
  }
  // target_pose_valid
  if (lhs->target_pose_valid != rhs->target_pose_valid) {
    return false;
  }
  // log
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->log), &(rhs->log)))
  {
    return false;
  }
  return true;
}

bool
cypick_msgs__msg__RobotServerObservation__copy(
  const cypick_msgs__msg__RobotServerObservation * input,
  cypick_msgs__msg__RobotServerObservation * output)
{
  if (!input || !output) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__copy(
      &(input->header), &(output->header)))
  {
    return false;
  }
  // target_pose
  if (!geometry_msgs__msg__PoseStamped__copy(
      &(input->target_pose), &(output->target_pose)))
  {
    return false;
  }
  // target_pose_valid
  output->target_pose_valid = input->target_pose_valid;
  // log
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->log), &(output->log)))
  {
    return false;
  }
  return true;
}

cypick_msgs__msg__RobotServerObservation *
cypick_msgs__msg__RobotServerObservation__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__RobotServerObservation * msg = (cypick_msgs__msg__RobotServerObservation *)allocator.allocate(sizeof(cypick_msgs__msg__RobotServerObservation), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__msg__RobotServerObservation));
  bool success = cypick_msgs__msg__RobotServerObservation__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__msg__RobotServerObservation__destroy(cypick_msgs__msg__RobotServerObservation * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__msg__RobotServerObservation__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__msg__RobotServerObservation__Sequence__init(cypick_msgs__msg__RobotServerObservation__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__RobotServerObservation * data = NULL;

  if (size) {
    data = (cypick_msgs__msg__RobotServerObservation *)allocator.zero_allocate(size, sizeof(cypick_msgs__msg__RobotServerObservation), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__msg__RobotServerObservation__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__msg__RobotServerObservation__fini(&data[i - 1]);
      }
      allocator.deallocate(data, allocator.state);
      return false;
    }
  }
  array->data = data;
  array->size = size;
  array->capacity = size;
  return true;
}

void
cypick_msgs__msg__RobotServerObservation__Sequence__fini(cypick_msgs__msg__RobotServerObservation__Sequence * array)
{
  if (!array) {
    return;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();

  if (array->data) {
    // ensure that data and capacity values are consistent
    assert(array->capacity > 0);
    // finalize all array elements
    for (size_t i = 0; i < array->capacity; ++i) {
      cypick_msgs__msg__RobotServerObservation__fini(&array->data[i]);
    }
    allocator.deallocate(array->data, allocator.state);
    array->data = NULL;
    array->size = 0;
    array->capacity = 0;
  } else {
    // ensure that data, size, and capacity values are consistent
    assert(0 == array->size);
    assert(0 == array->capacity);
  }
}

cypick_msgs__msg__RobotServerObservation__Sequence *
cypick_msgs__msg__RobotServerObservation__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__RobotServerObservation__Sequence * array = (cypick_msgs__msg__RobotServerObservation__Sequence *)allocator.allocate(sizeof(cypick_msgs__msg__RobotServerObservation__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__msg__RobotServerObservation__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__msg__RobotServerObservation__Sequence__destroy(cypick_msgs__msg__RobotServerObservation__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__msg__RobotServerObservation__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__msg__RobotServerObservation__Sequence__are_equal(const cypick_msgs__msg__RobotServerObservation__Sequence * lhs, const cypick_msgs__msg__RobotServerObservation__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__msg__RobotServerObservation__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__msg__RobotServerObservation__Sequence__copy(
  const cypick_msgs__msg__RobotServerObservation__Sequence * input,
  cypick_msgs__msg__RobotServerObservation__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__msg__RobotServerObservation);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__msg__RobotServerObservation * data =
      (cypick_msgs__msg__RobotServerObservation *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__msg__RobotServerObservation__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__msg__RobotServerObservation__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__msg__RobotServerObservation__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
