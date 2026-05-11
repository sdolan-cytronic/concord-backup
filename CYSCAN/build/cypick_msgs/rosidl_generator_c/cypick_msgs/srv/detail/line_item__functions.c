// generated from rosidl_generator_c/resource/idl__functions.c.em
// with input from cypick_msgs:srv/LineItem.idl
// generated code does not contain a copyright notice
#include "cypick_msgs/srv/detail/line_item__functions.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "rcutils/allocator.h"

// Include directives for member types
// Member `sku`
// Member `units`
// Member `zpl_data_base64`
#include "rosidl_runtime_c/string_functions.h"

bool
cypick_msgs__srv__LineItem_Request__init(cypick_msgs__srv__LineItem_Request * msg)
{
  if (!msg) {
    return false;
  }
  // sku
  if (!rosidl_runtime_c__String__init(&msg->sku)) {
    cypick_msgs__srv__LineItem_Request__fini(msg);
    return false;
  }
  // quantity
  // pick_current
  // pick_total
  // expected_width
  // expected_length
  // units
  if (!rosidl_runtime_c__String__init(&msg->units)) {
    cypick_msgs__srv__LineItem_Request__fini(msg);
    return false;
  }
  // tolerance_pct
  // zpl_data_base64
  if (!rosidl_runtime_c__String__init(&msg->zpl_data_base64)) {
    cypick_msgs__srv__LineItem_Request__fini(msg);
    return false;
  }
  // autobagger_mode
  return true;
}

void
cypick_msgs__srv__LineItem_Request__fini(cypick_msgs__srv__LineItem_Request * msg)
{
  if (!msg) {
    return;
  }
  // sku
  rosidl_runtime_c__String__fini(&msg->sku);
  // quantity
  // pick_current
  // pick_total
  // expected_width
  // expected_length
  // units
  rosidl_runtime_c__String__fini(&msg->units);
  // tolerance_pct
  // zpl_data_base64
  rosidl_runtime_c__String__fini(&msg->zpl_data_base64);
  // autobagger_mode
}

bool
cypick_msgs__srv__LineItem_Request__are_equal(const cypick_msgs__srv__LineItem_Request * lhs, const cypick_msgs__srv__LineItem_Request * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // sku
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->sku), &(rhs->sku)))
  {
    return false;
  }
  // quantity
  if (lhs->quantity != rhs->quantity) {
    return false;
  }
  // pick_current
  if (lhs->pick_current != rhs->pick_current) {
    return false;
  }
  // pick_total
  if (lhs->pick_total != rhs->pick_total) {
    return false;
  }
  // expected_width
  if (lhs->expected_width != rhs->expected_width) {
    return false;
  }
  // expected_length
  if (lhs->expected_length != rhs->expected_length) {
    return false;
  }
  // units
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->units), &(rhs->units)))
  {
    return false;
  }
  // tolerance_pct
  if (lhs->tolerance_pct != rhs->tolerance_pct) {
    return false;
  }
  // zpl_data_base64
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->zpl_data_base64), &(rhs->zpl_data_base64)))
  {
    return false;
  }
  // autobagger_mode
  if (lhs->autobagger_mode != rhs->autobagger_mode) {
    return false;
  }
  return true;
}

bool
cypick_msgs__srv__LineItem_Request__copy(
  const cypick_msgs__srv__LineItem_Request * input,
  cypick_msgs__srv__LineItem_Request * output)
{
  if (!input || !output) {
    return false;
  }
  // sku
  if (!rosidl_runtime_c__String__copy(
      &(input->sku), &(output->sku)))
  {
    return false;
  }
  // quantity
  output->quantity = input->quantity;
  // pick_current
  output->pick_current = input->pick_current;
  // pick_total
  output->pick_total = input->pick_total;
  // expected_width
  output->expected_width = input->expected_width;
  // expected_length
  output->expected_length = input->expected_length;
  // units
  if (!rosidl_runtime_c__String__copy(
      &(input->units), &(output->units)))
  {
    return false;
  }
  // tolerance_pct
  output->tolerance_pct = input->tolerance_pct;
  // zpl_data_base64
  if (!rosidl_runtime_c__String__copy(
      &(input->zpl_data_base64), &(output->zpl_data_base64)))
  {
    return false;
  }
  // autobagger_mode
  output->autobagger_mode = input->autobagger_mode;
  return true;
}

cypick_msgs__srv__LineItem_Request *
cypick_msgs__srv__LineItem_Request__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Request * msg = (cypick_msgs__srv__LineItem_Request *)allocator.allocate(sizeof(cypick_msgs__srv__LineItem_Request), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__srv__LineItem_Request));
  bool success = cypick_msgs__srv__LineItem_Request__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__srv__LineItem_Request__destroy(cypick_msgs__srv__LineItem_Request * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__srv__LineItem_Request__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__srv__LineItem_Request__Sequence__init(cypick_msgs__srv__LineItem_Request__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Request * data = NULL;

  if (size) {
    data = (cypick_msgs__srv__LineItem_Request *)allocator.zero_allocate(size, sizeof(cypick_msgs__srv__LineItem_Request), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__srv__LineItem_Request__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__srv__LineItem_Request__fini(&data[i - 1]);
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
cypick_msgs__srv__LineItem_Request__Sequence__fini(cypick_msgs__srv__LineItem_Request__Sequence * array)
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
      cypick_msgs__srv__LineItem_Request__fini(&array->data[i]);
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

cypick_msgs__srv__LineItem_Request__Sequence *
cypick_msgs__srv__LineItem_Request__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Request__Sequence * array = (cypick_msgs__srv__LineItem_Request__Sequence *)allocator.allocate(sizeof(cypick_msgs__srv__LineItem_Request__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__srv__LineItem_Request__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__srv__LineItem_Request__Sequence__destroy(cypick_msgs__srv__LineItem_Request__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__srv__LineItem_Request__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__srv__LineItem_Request__Sequence__are_equal(const cypick_msgs__srv__LineItem_Request__Sequence * lhs, const cypick_msgs__srv__LineItem_Request__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__srv__LineItem_Request__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__srv__LineItem_Request__Sequence__copy(
  const cypick_msgs__srv__LineItem_Request__Sequence * input,
  cypick_msgs__srv__LineItem_Request__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__srv__LineItem_Request);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__srv__LineItem_Request * data =
      (cypick_msgs__srv__LineItem_Request *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__srv__LineItem_Request__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__srv__LineItem_Request__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__srv__LineItem_Request__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}


// Include directives for member types
// Member `message`
// already included above
// #include "rosidl_runtime_c/string_functions.h"

bool
cypick_msgs__srv__LineItem_Response__init(cypick_msgs__srv__LineItem_Response * msg)
{
  if (!msg) {
    return false;
  }
  // success
  // message
  if (!rosidl_runtime_c__String__init(&msg->message)) {
    cypick_msgs__srv__LineItem_Response__fini(msg);
    return false;
  }
  return true;
}

void
cypick_msgs__srv__LineItem_Response__fini(cypick_msgs__srv__LineItem_Response * msg)
{
  if (!msg) {
    return;
  }
  // success
  // message
  rosidl_runtime_c__String__fini(&msg->message);
}

bool
cypick_msgs__srv__LineItem_Response__are_equal(const cypick_msgs__srv__LineItem_Response * lhs, const cypick_msgs__srv__LineItem_Response * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  // success
  if (lhs->success != rhs->success) {
    return false;
  }
  // message
  if (!rosidl_runtime_c__String__are_equal(
      &(lhs->message), &(rhs->message)))
  {
    return false;
  }
  return true;
}

bool
cypick_msgs__srv__LineItem_Response__copy(
  const cypick_msgs__srv__LineItem_Response * input,
  cypick_msgs__srv__LineItem_Response * output)
{
  if (!input || !output) {
    return false;
  }
  // success
  output->success = input->success;
  // message
  if (!rosidl_runtime_c__String__copy(
      &(input->message), &(output->message)))
  {
    return false;
  }
  return true;
}

cypick_msgs__srv__LineItem_Response *
cypick_msgs__srv__LineItem_Response__create()
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Response * msg = (cypick_msgs__srv__LineItem_Response *)allocator.allocate(sizeof(cypick_msgs__srv__LineItem_Response), allocator.state);
  if (!msg) {
    return NULL;
  }
  memset(msg, 0, sizeof(cypick_msgs__srv__LineItem_Response));
  bool success = cypick_msgs__srv__LineItem_Response__init(msg);
  if (!success) {
    allocator.deallocate(msg, allocator.state);
    return NULL;
  }
  return msg;
}

void
cypick_msgs__srv__LineItem_Response__destroy(cypick_msgs__srv__LineItem_Response * msg)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (msg) {
    cypick_msgs__srv__LineItem_Response__fini(msg);
  }
  allocator.deallocate(msg, allocator.state);
}


bool
cypick_msgs__srv__LineItem_Response__Sequence__init(cypick_msgs__srv__LineItem_Response__Sequence * array, size_t size)
{
  if (!array) {
    return false;
  }
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Response * data = NULL;

  if (size) {
    data = (cypick_msgs__srv__LineItem_Response *)allocator.zero_allocate(size, sizeof(cypick_msgs__srv__LineItem_Response), allocator.state);
    if (!data) {
      return false;
    }
    // initialize all array elements
    size_t i;
    for (i = 0; i < size; ++i) {
      bool success = cypick_msgs__srv__LineItem_Response__init(&data[i]);
      if (!success) {
        break;
      }
    }
    if (i < size) {
      // if initialization failed finalize the already initialized array elements
      for (; i > 0; --i) {
        cypick_msgs__srv__LineItem_Response__fini(&data[i - 1]);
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
cypick_msgs__srv__LineItem_Response__Sequence__fini(cypick_msgs__srv__LineItem_Response__Sequence * array)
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
      cypick_msgs__srv__LineItem_Response__fini(&array->data[i]);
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

cypick_msgs__srv__LineItem_Response__Sequence *
cypick_msgs__srv__LineItem_Response__Sequence__create(size_t size)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  cypick_msgs__srv__LineItem_Response__Sequence * array = (cypick_msgs__srv__LineItem_Response__Sequence *)allocator.allocate(sizeof(cypick_msgs__srv__LineItem_Response__Sequence), allocator.state);
  if (!array) {
    return NULL;
  }
  bool success = cypick_msgs__srv__LineItem_Response__Sequence__init(array, size);
  if (!success) {
    allocator.deallocate(array, allocator.state);
    return NULL;
  }
  return array;
}

void
cypick_msgs__srv__LineItem_Response__Sequence__destroy(cypick_msgs__srv__LineItem_Response__Sequence * array)
{
  rcutils_allocator_t allocator = rcutils_get_default_allocator();
  if (array) {
    cypick_msgs__srv__LineItem_Response__Sequence__fini(array);
  }
  allocator.deallocate(array, allocator.state);
}

bool
cypick_msgs__srv__LineItem_Response__Sequence__are_equal(const cypick_msgs__srv__LineItem_Response__Sequence * lhs, const cypick_msgs__srv__LineItem_Response__Sequence * rhs)
{
  if (!lhs || !rhs) {
    return false;
  }
  if (lhs->size != rhs->size) {
    return false;
  }
  for (size_t i = 0; i < lhs->size; ++i) {
    if (!cypick_msgs__srv__LineItem_Response__are_equal(&(lhs->data[i]), &(rhs->data[i]))) {
      return false;
    }
  }
  return true;
}

bool
cypick_msgs__srv__LineItem_Response__Sequence__copy(
  const cypick_msgs__srv__LineItem_Response__Sequence * input,
  cypick_msgs__srv__LineItem_Response__Sequence * output)
{
  if (!input || !output) {
    return false;
  }
  if (output->capacity < input->size) {
    const size_t allocation_size =
      input->size * sizeof(cypick_msgs__srv__LineItem_Response);
    rcutils_allocator_t allocator = rcutils_get_default_allocator();
    cypick_msgs__srv__LineItem_Response * data =
      (cypick_msgs__srv__LineItem_Response *)allocator.reallocate(
      output->data, allocation_size, allocator.state);
    if (!data) {
      return false;
    }
    // If reallocation succeeded, memory may or may not have been moved
    // to fulfill the allocation request, invalidating output->data.
    output->data = data;
    for (size_t i = output->capacity; i < input->size; ++i) {
      if (!cypick_msgs__srv__LineItem_Response__init(&output->data[i])) {
        // If initialization of any new item fails, roll back
        // all previously initialized items. Existing items
        // in output are to be left unmodified.
        for (; i-- > output->capacity; ) {
          cypick_msgs__srv__LineItem_Response__fini(&output->data[i]);
        }
        return false;
      }
    }
    output->capacity = input->size;
  }
  output->size = input->size;
  for (size_t i = 0; i < input->size; ++i) {
    if (!cypick_msgs__srv__LineItem_Response__copy(
        &(input->data[i]), &(output->data[i])))
    {
      return false;
    }
  }
  return true;
}
