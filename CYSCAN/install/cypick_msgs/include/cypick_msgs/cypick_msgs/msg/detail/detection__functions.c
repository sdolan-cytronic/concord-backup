// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cypick_msgs:msg/Detection.idl
// generated code does not contain a copyright notice
#include "cypick_msgs/msg/detail/detection__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `class_id`
#include "rosidl_runtime_c/string_functions.h"
// Member `pose`
#include "geometry_msgs/msg/detail/pose__functions.h"

bool
cypick_msgs__msg__Detection__init(cypick_msgs__msg__Detection * msg)
{
  if (!msg) {
    return false;
  }
  // class_id
  if (!rosidl_runtime_c__String__init(&msg->class_id)) {
    cypick_msgs__msg__Detection__fini(msg);
    return false;
  }
  // confidence
  // rect_x
  // rect_y
  // rect_width
  // rect_height
  // center_x
  // center_y
  // depth
  // flatness_score
  // normal_score
  // base_x
  // base_y
  // base_z
  // physical_width
  // physical_height
  // pose
  if (!geometry_msgs__msg__Pose__init(&msg->pose)) {
    cypick_msgs__msg__Detection__fini(msg);
    return false;
  }
  return true;
}

void
cypick_msgs__msg__Detection__fini(cypick_msgs__msg__Detection * msg)
{
  if (!msg) {
    return;
  }
  // class_id
  rosidl_runtime_c__String__fini(&msg->class_id);
  // confidence
  // rect_x
  // rect_y
  // rect_width
  // rect_height
  // center_x
  // center_y
  // depth
  // flatness_score
  // normal_score
  // base_x
  // base_y
  // base_z
  // physical_width
  // physical_height
  // pose
  geometry_msgs__msg__Pose__fini(&msg->pose);
}

bool
cypick_msgs__msg__Detection__are_equal(const cypick_msgs__msg__Detection * lhs, const cypick_msgs__msg__Detection * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // class_id
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->class_id), &(rhs->class_id)))
  {
    return false;
  }
  // confidence
  if (lhs->confidence != rhs->confidence) {
    return false;
  }
  // rect_x
  if (lhs->rect_x != rhs->rect_x) {
    return false;
  }
  // rect_y
  if (lhs->rect_y != rhs->rect_y) {
    return false;
  }
  // rect_width
  if (lhs->rect_width != rhs->rect_width) {
    return false;
  }
  // rect_height
  if (lhs->rect_height != rhs->rect_height) {
    return false;
  }
  // center_x
  if (lhs->center_x != rhs->center_x) {
    return false;
  }
  // center_y
  if (lhs->center_y != rhs->center_y) {
    return false;
  }
  // depth
  if (lhs->depth != rhs->depth) {
    return false;
  }
  // flatness_score
  if (lhs->flatness_score != rhs->flatness_score) {
    return false;
  }
  // normal_score
  if (lhs->normal_score != rhs->normal_score) {
    return false;
  }
  // base_x
  if (lhs->base_x != rhs->base_x) {
    return false;
  }
  // base_y
  if (lhs->base_y != rhs->base_y) {
    return false;
  }
  // base_z
  if (lhs->base_z != rhs->base_z) {
    return false;
  }
  // physical_width
  if (lhs->physical_width != rhs->physical_width) {
    return false;
  }
  // physical_height
  if (lhs->physical_height != rhs->physical_height) {
    return false;
  }
  // pose
  if (!geometry_msgs__msg__Pose__are_equal(
      &(lhs->pose), &(rhs->pose)))
  {
    return false;
  }
  return true;
}

bool
cypick_msgs__msg__Detection__copy(
  const cypick_msgs__msg__Detection * input,
  cypick_msgs__msg__Detection * output)
{
  if (!input || !output) {
    return false;
  }
  // class_id
  if (!rosidl_runtime_c__String__copy(
      &(input->class_id), &(output->class_id)))
  {
    return false;
  }
  // confidence
  output->confidence = input->confidence;
  // rect_x
  output->rect_x = input->rect_x;
  // rect_y
  output->rect_y = input->rect_y;
  // rect_width
  output->rect_width = input->rect_width;
  // rect_height
  output->rect_height = input->rect_height;
  // center_x
  output->center_x = input->center_x;
  // center_y
  output->center_y = input->center_y;
  // depth
  output->depth = input->depth;
  // flatness_score
  output->flatness_score = input->flatness_score;
  // normal_score
  output->normal_score = input->normal_score;
  // base_x
  output->base_x = input->base_x;
  // base_y
  output->base_y = input->base_y;
  // base_z
  output->base_z = input->base_z;
  // physical_width
  output->physical_width = input->physical_width;
  // physical_height
  output->physical_height = input->physical_height;
  // pose
  if (!geometry_msgs__msg__Pose__copy(
      &(input->pose), &(output->pose)))
  {
    return false;
  }
  return true;
}

cypick_msgs__msg__Detection *
cypick_msgs__msg__Detection__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__Detection * msg = (cypick_msgs__msg__Detection *)allocator.allocate(sizeof(cypick_msgs__msg__Detection), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__msg__Detection));
  bool success = cypick_msgs__msg__Detection__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__msg__Detection__destroy(cypick_msgs__msg__Detection * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__msg__Detection__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__msg__Detection__Sequence__init(cypick_msgs__msg__Detection__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__Detection * data = NULL;

  if (size) {
    data = (cypick_msgs__msg__Detection *)allocator.zero_allocate(size, sizeof(cypick_msgs__msg__Detection), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__msg__Detection__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__msg__Detection__fini(&data[i - 1]);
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
cypick_msgs__msg__Detection__Sequence__fini(cypick_msgs__msg__Detection__Sequence * array)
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
      cypick_msgs__msg__Detection__fini(&array->data[i]);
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

cypick_msgs__msg__Detection__Sequence *
cypick_msgs__msg__Detection__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__Detection__Sequence * array = (cypick_msgs__msg__Detection__Sequence *)allocator.allocate(sizeof(cypick_msgs__msg__Detection__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__msg__Detection__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__msg__Detection__Sequence__destroy(cypick_msgs__msg__Detection__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__msg__Detection__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__msg__Detection__Sequence__are_equal(const cypick_msgs__msg__Detection__Sequence * lhs, const cypick_msgs__msg__Detection__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__msg__Detection__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__msg__Detection__Sequence__copy(
  const cypick_msgs__msg__Detection__Sequence * input,
  cypick_msgs__msg__Detection__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__msg__Detection);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__msg__Detection * data =
      (cypick_msgs__msg__Detection *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__msg__Detection__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__msg__Detection__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__msg__Detection__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
