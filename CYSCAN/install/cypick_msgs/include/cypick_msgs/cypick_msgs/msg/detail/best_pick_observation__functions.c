// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cypick_msgs:msg/BestPickObservation.idl
// generated code does not contain a copyright notice
#include "cypick_msgs/msg/detail/best_pick_observation__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"


// Include directives for member types
// Member `header`
#include "std_msgs/msg/detail/header__functions.h"
// Member `log`
#include "rosidl_runtime_c/string_functions.h"

bool
cypick_msgs__msg__BestPickObservation__init(cypick_msgs__msg__BestPickObservation * msg)
{
  if (!msg) {
    return false;
  }
  // header
  if (!std_msgs__msg__Header__init(&msg->header)) {
    cypick_msgs__msg__BestPickObservation__fini(msg);
    return false;
  }
  // log
  if (!rosidl_runtime_c__String__Sequence__init(&msg->log, 0)) {
    cypick_msgs__msg__BestPickObservation__fini(msg);
    return false;
  }
  return true;
}

void
cypick_msgs__msg__BestPickObservation__fini(cypick_msgs__msg__BestPickObservation * msg)
{
  if (!msg) {
    return;
  }
  // header
  std_msgs__msg__Header__fini(&msg->header);
  // log
  rosidl_runtime_c__String__Sequence__fini(&msg->log);
}

bool
cypick_msgs__msg__BestPickObservation__are_equal(const cypick_msgs__msg__BestPickObservation * lhs, const cypick_msgs__msg__BestPickObservation * rhs)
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
  // log
  if (!rosidl_runtime_c__String__Sequence__are_equal(
      &(lhs->log), &(rhs->log)))
  {
    return false;
  }
  return true;
}

bool
cypick_msgs__msg__BestPickObservation__copy(
  const cypick_msgs__msg__BestPickObservation * input,
  cypick_msgs__msg__BestPickObservation * output)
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
  // log
  if (!rosidl_runtime_c__String__Sequence__copy(
      &(input->log), &(output->log)))
  {
    return false;
  }
  return true;
}

cypick_msgs__msg__BestPickObservation *
cypick_msgs__msg__BestPickObservation__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__BestPickObservation * msg = (cypick_msgs__msg__BestPickObservation *)allocator.allocate(sizeof(cypick_msgs__msg__BestPickObservation), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__msg__BestPickObservation));
  bool success = cypick_msgs__msg__BestPickObservation__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__msg__BestPickObservation__destroy(cypick_msgs__msg__BestPickObservation * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__msg__BestPickObservation__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__msg__BestPickObservation__Sequence__init(cypick_msgs__msg__BestPickObservation__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__BestPickObservation * data = NULL;

  if (size) {
    data = (cypick_msgs__msg__BestPickObservation *)allocator.zero_allocate(size, sizeof(cypick_msgs__msg__BestPickObservation), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__msg__BestPickObservation__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__msg__BestPickObservation__fini(&data[i - 1]);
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
cypick_msgs__msg__BestPickObservation__Sequence__fini(cypick_msgs__msg__BestPickObservation__Sequence * array)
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
      cypick_msgs__msg__BestPickObservation__fini(&array->data[i]);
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

cypick_msgs__msg__BestPickObservation__Sequence *
cypick_msgs__msg__BestPickObservation__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__msg__BestPickObservation__Sequence * array = (cypick_msgs__msg__BestPickObservation__Sequence *)allocator.allocate(sizeof(cypick_msgs__msg__BestPickObservation__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__msg__BestPickObservation__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__msg__BestPickObservation__Sequence__destroy(cypick_msgs__msg__BestPickObservation__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__msg__BestPickObservation__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__msg__BestPickObservation__Sequence__are_equal(const cypick_msgs__msg__BestPickObservation__Sequence * lhs, const cypick_msgs__msg__BestPickObservation__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__msg__BestPickObservation__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__msg__BestPickObservation__Sequence__copy(
  const cypick_msgs__msg__BestPickObservation__Sequence * input,
  cypick_msgs__msg__BestPickObservation__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__msg__BestPickObservation);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__msg__BestPickObservation * data =
      (cypick_msgs__msg__BestPickObservation *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__msg__BestPickObservation__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__msg__BestPickObservation__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__msg__BestPickObservation__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
