// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from cypick_msgs:srv/SetZPLData.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__FUNCTIONS_H_
#define CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "cypick_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "cypick_msgs/srv/detail/set_zpl_data__struct.h"

/// Initialize srv/SetZPLData message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * cypick_msgs__srv__SetZPLData_Request
 * )) before or use
 * cypick_msgs__srv__SetZPLData_Request__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__init(cypick_msgs__srv__SetZPLData_Request * msg);

/// Finalize srv/SetZPLData message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Request__fini(cypick_msgs__srv__SetZPLData_Request * msg);

/// Create srv/SetZPLData message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * cypick_msgs__srv__SetZPLData_Request__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__srv__SetZPLData_Request *
cypick_msgs__srv__SetZPLData_Request__create();

/// Destroy srv/SetZPLData message.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Request__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Request__destroy(cypick_msgs__srv__SetZPLData_Request * msg);

/// Check for srv/SetZPLData message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__are_equal(const cypick_msgs__srv__SetZPLData_Request * lhs, const cypick_msgs__srv__SetZPLData_Request * rhs);

/// Copy a srv/SetZPLData message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__copy(
  const cypick_msgs__srv__SetZPLData_Request * input,
  cypick_msgs__srv__SetZPLData_Request * output);

/// Initialize array of srv/SetZPLData messages.
/**
 * It allocates the memory for the number of elements and calls
 * cypick_msgs__srv__SetZPLData_Request__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__Sequence__init(cypick_msgs__srv__SetZPLData_Request__Sequence * array, size_t size);

/// Finalize array of srv/SetZPLData messages.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Request__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Request__Sequence__fini(cypick_msgs__srv__SetZPLData_Request__Sequence * array);

/// Create array of srv/SetZPLData messages.
/**
 * It allocates the memory for the array and calls
 * cypick_msgs__srv__SetZPLData_Request__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__srv__SetZPLData_Request__Sequence *
cypick_msgs__srv__SetZPLData_Request__Sequence__create(size_t size);

/// Destroy array of srv/SetZPLData messages.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Request__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Request__Sequence__destroy(cypick_msgs__srv__SetZPLData_Request__Sequence * array);

/// Check for srv/SetZPLData message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__Sequence__are_equal(const cypick_msgs__srv__SetZPLData_Request__Sequence * lhs, const cypick_msgs__srv__SetZPLData_Request__Sequence * rhs);

/// Copy an array of srv/SetZPLData messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Request__Sequence__copy(
  const cypick_msgs__srv__SetZPLData_Request__Sequence * input,
  cypick_msgs__srv__SetZPLData_Request__Sequence * output);

/// Initialize srv/SetZPLData message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * cypick_msgs__srv__SetZPLData_Response
 * )) before or use
 * cypick_msgs__srv__SetZPLData_Response__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__init(cypick_msgs__srv__SetZPLData_Response * msg);

/// Finalize srv/SetZPLData message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Response__fini(cypick_msgs__srv__SetZPLData_Response * msg);

/// Create srv/SetZPLData message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * cypick_msgs__srv__SetZPLData_Response__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__srv__SetZPLData_Response *
cypick_msgs__srv__SetZPLData_Response__create();

/// Destroy srv/SetZPLData message.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Response__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Response__destroy(cypick_msgs__srv__SetZPLData_Response * msg);

/// Check for srv/SetZPLData message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__are_equal(const cypick_msgs__srv__SetZPLData_Response * lhs, const cypick_msgs__srv__SetZPLData_Response * rhs);

/// Copy a srv/SetZPLData message.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source message pointer.
 * \param[out] output The target message pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer is null
 *   or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__copy(
  const cypick_msgs__srv__SetZPLData_Response * input,
  cypick_msgs__srv__SetZPLData_Response * output);

/// Initialize array of srv/SetZPLData messages.
/**
 * It allocates the memory for the number of elements and calls
 * cypick_msgs__srv__SetZPLData_Response__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__Sequence__init(cypick_msgs__srv__SetZPLData_Response__Sequence * array, size_t size);

/// Finalize array of srv/SetZPLData messages.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Response__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Response__Sequence__fini(cypick_msgs__srv__SetZPLData_Response__Sequence * array);

/// Create array of srv/SetZPLData messages.
/**
 * It allocates the memory for the array and calls
 * cypick_msgs__srv__SetZPLData_Response__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__srv__SetZPLData_Response__Sequence *
cypick_msgs__srv__SetZPLData_Response__Sequence__create(size_t size);

/// Destroy array of srv/SetZPLData messages.
/**
 * It calls
 * cypick_msgs__srv__SetZPLData_Response__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__srv__SetZPLData_Response__Sequence__destroy(cypick_msgs__srv__SetZPLData_Response__Sequence * array);

/// Check for srv/SetZPLData message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__Sequence__are_equal(const cypick_msgs__srv__SetZPLData_Response__Sequence * lhs, const cypick_msgs__srv__SetZPLData_Response__Sequence * rhs);

/// Copy an array of srv/SetZPLData messages.
/**
 * This functions performs a deep copy, as opposed to the shallow copy that
 * plain assignment yields.
 *
 * \param[in] input The source array pointer.
 * \param[out] output The target array pointer, which must
 *   have been initialized before calling this function.
 * \return true if successful, or false if either pointer
 *   is null or memory allocation fails.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__srv__SetZPLData_Response__Sequence__copy(
  const cypick_msgs__srv__SetZPLData_Response__Sequence * input,
  cypick_msgs__srv__SetZPLData_Response__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__SRV__DETAIL__SET_ZPL_DATA__FUNCTIONS_H_
