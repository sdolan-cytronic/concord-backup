// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice
#include "cypick_msgs/msg/detail/grip_quality__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


bool
cypick_msgs__msg__GripQuality__init(cypick_msgs__msg__GripQuality * msg)
{
  if (!msg) {
    return false;
  }
  // quality
  return true;
}

void
cypick_msgs__msg__GripQuality__fini(cypick_msgs__msg__GripQuality * msg)
{
  if (!msg) {
    return;
  }
  // quality
}

bool
cypick_msgs__msg__GripQuality__are_equal(const cypick_msgs__msg__GripQuality * lhs, const cypick_msgs__msg__GripQuality * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // quality
  if (lhs->quality != rhs->quality) {
    return false;
  }
  return true;
}

bool
cypick_msgs__msg__GripQuality__copy(
  const cypick_msgs__msg__GripQuality * input,
  cypick_msgs__msg__GripQuality * output)
{
  if (!input || !output) {
    return false;
  }
  // quality
  output->quality = input->quality;
  return true;
}

cypick_msgs__msg__GripQuality *
cypick_msgs__msg__GripQuality__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__GripQuality * msg = (cypick_msgs__msg__GripQuality *)allocator.allocate(sizeof(cypick_msgs__msg__GripQuality), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__msg__GripQuality));
  bool success = cypick_msgs__msg__GripQuality__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__msg__GripQuality__destroy(cypick_msgs__msg__GripQuality * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__msg__GripQuality__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__msg__GripQuality__Sequence__init(cypick_msgs__msg__GripQuality__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__GripQuality * data = NULL;

  if (size) {
    data = (cypick_msgs__msg__GripQuality *)allocator.zero_allocate(size, sizeof(cypick_msgs__msg__GripQuality), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__msg__GripQuality__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__msg__GripQuality__fini(&data[i - 1]);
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
cypick_msgs__msg__GripQuality__Sequence__fini(cypick_msgs__msg__GripQuality__Sequence * array)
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
      cypick_msgs__msg__GripQuality__fini(&array->data[i]);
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

cypick_msgs__msg__GripQuality__Sequence *
cypick_msgs__msg__GripQuality__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__GripQuality__Sequence * array = (cypick_msgs__msg__GripQuality__Sequence *)allocator.allocate(sizeof(cypick_msgs__msg__GripQuality__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__msg__GripQuality__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__msg__GripQuality__Sequence__destroy(cypick_msgs__msg__GripQuality__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__msg__GripQuality__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__msg__GripQuality__Sequence__are_equal(const cypick_msgs__msg__GripQuality__Sequence * lhs, const cypick_msgs__msg__GripQuality__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__msg__GripQuality__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__msg__GripQuality__Sequence__copy(
  const cypick_msgs__msg__GripQuality__Sequence * input,
  cypick_msgs__msg__GripQuality__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__msg__GripQuality);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__msg__GripQuality * data =
      (cypick_msgs__msg__GripQuality *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__msg__GripQuality__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__msg__GripQuality__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__msg__GripQuality__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
