// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from cypick_msgs:msg/BestPickObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__FUNCTIONS_H_
#define CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "cypick_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "cypick_msgs/msg/detail/best_pick_observation__struct.h"

/// Initialize msg/BestPickObservation message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * cypick_msgs__msg__BestPickObservation
 * )) before or use
 * cypick_msgs__msg__BestPickObservation__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__BestPickObservation__init(cypick_msgs__msg__BestPickObservation * msg);

/// Finalize msg/BestPickObservation message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__BestPickObservation__fini(cypick_msgs__msg__BestPickObservation * msg);

/// Create msg/BestPickObservation message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * cypick_msgs__msg__BestPickObservation__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__msg__BestPickObservation *
cypick_msgs__msg__BestPickObservation__create();

/// Destroy msg/BestPickObservation message.
/**
 * It calls
 * cypick_msgs__msg__BestPickObservation__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__BestPickObservation__destroy(cypick_msgs__msg__BestPickObservation * msg);

/// Check for msg/BestPickObservation message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__BestPickObservation__are_equal(const cypick_msgs__msg__BestPickObservation * lhs, const cypick_msgs__msg__BestPickObservation * rhs);

/// Copy a msg/BestPickObservation message.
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
cypick_msgs__msg__BestPickObservation__copy(
  const cypick_msgs__msg__BestPickObservation * input,
  cypick_msgs__msg__BestPickObservation * output);

/// Initialize array of msg/BestPickObservation messages.
/**
 * It allocates the memory for the number of elements and calls
 * cypick_msgs__msg__BestPickObservation__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__BestPickObservation__Sequence__init(cypick_msgs__msg__BestPickObservation__Sequence * array, size_t size);

/// Finalize array of msg/BestPickObservation messages.
/**
 * It calls
 * cypick_msgs__msg__BestPickObservation__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__BestPickObservation__Sequence__fini(cypick_msgs__msg__BestPickObservation__Sequence * array);

/// Create array of msg/BestPickObservation messages.
/**
 * It allocates the memory for the array and calls
 * cypick_msgs__msg__BestPickObservation__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__msg__BestPickObservation__Sequence *
cypick_msgs__msg__BestPickObservation__Sequence__create(size_t size);

/// Destroy array of msg/BestPickObservation messages.
/**
 * It calls
 * cypick_msgs__msg__BestPickObservation__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__BestPickObservation__Sequence__destroy(cypick_msgs__msg__BestPickObservation__Sequence * array);

/// Check for msg/BestPickObservation message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__BestPickObservation__Sequence__are_equal(const cypick_msgs__msg__BestPickObservation__Sequence * lhs, const cypick_msgs__msg__BestPickObservation__Sequence * rhs);

/// Copy an array of msg/BestPickObservation messages.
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
cypick_msgs__msg__BestPickObservation__Sequence__copy(
  const cypick_msgs__msg__BestPickObservation__Sequence * input,
  cypick_msgs__msg__BestPickObservation__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__BEST_PICK_OBSERVATION__FUNCTIONS_H_
