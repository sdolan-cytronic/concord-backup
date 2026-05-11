// generated from rosidl_generator_c/resource/idl__functions.h.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__FUNCTIONS_H_
#define CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__FUNCTIONS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdbool.h>
#include <stdlib.h>

#include "rosidl_runtime_c/visibility_control.h"
#include "cypick_msgs/msg/rosidl_generator_c__visibility_control.h"

#include "cypick_msgs/msg/detail/robot_server_observation__struct.h"

/// Initialize msg/RobotServerObservation message.
/**
 * If the init function is called twice for the same message without
 * calling fini inbetween previously allocated memory will be leaked.
 * \param[in,out] msg The previously allocated message pointer.
 * Fields without a default value will not be initialized by this function.
 * You might want to call memset(msg, 0, sizeof(
 * cypick_msgs__msg__RobotServerObservation
 * )) before or use
 * cypick_msgs__msg__RobotServerObservation__create()
 * to allocate and initialize the message.
 * \return true if initialization was successful, otherwise false
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__RobotServerObservation__init(cypick_msgs__msg__RobotServerObservation * msg);

/// Finalize msg/RobotServerObservation message.
/**
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__RobotServerObservation__fini(cypick_msgs__msg__RobotServerObservation * msg);

/// Create msg/RobotServerObservation message.
/**
 * It allocates the memory for the message, sets the memory to zero, and
 * calls
 * cypick_msgs__msg__RobotServerObservation__init().
 * \return The pointer to the initialized message if successful,
 * otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__msg__RobotServerObservation *
cypick_msgs__msg__RobotServerObservation__create();

/// Destroy msg/RobotServerObservation message.
/**
 * It calls
 * cypick_msgs__msg__RobotServerObservation__fini()
 * and frees the memory of the message.
 * \param[in,out] msg The allocated message pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__RobotServerObservation__destroy(cypick_msgs__msg__RobotServerObservation * msg);

/// Check for msg/RobotServerObservation message equality.
/**
 * \param[in] lhs The message on the left hand size of the equality operator.
 * \param[in] rhs The message on the right hand size of the equality operator.
 * \return true if messages are equal, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__RobotServerObservation__are_equal(const cypick_msgs__msg__RobotServerObservation * lhs, const cypick_msgs__msg__RobotServerObservation * rhs);

/// Copy a msg/RobotServerObservation message.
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
cypick_msgs__msg__RobotServerObservation__copy(
  const cypick_msgs__msg__RobotServerObservation * input,
  cypick_msgs__msg__RobotServerObservation * output);

/// Initialize array of msg/RobotServerObservation messages.
/**
 * It allocates the memory for the number of elements and calls
 * cypick_msgs__msg__RobotServerObservation__init()
 * for each element of the array.
 * \param[in,out] array The allocated array pointer.
 * \param[in] size The size / capacity of the array.
 * \return true if initialization was successful, otherwise false
 * If the array pointer is valid and the size is zero it is guaranteed
 # to return true.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__RobotServerObservation__Sequence__init(cypick_msgs__msg__RobotServerObservation__Sequence * array, size_t size);

/// Finalize array of msg/RobotServerObservation messages.
/**
 * It calls
 * cypick_msgs__msg__RobotServerObservation__fini()
 * for each element of the array and frees the memory for the number of
 * elements.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__RobotServerObservation__Sequence__fini(cypick_msgs__msg__RobotServerObservation__Sequence * array);

/// Create array of msg/RobotServerObservation messages.
/**
 * It allocates the memory for the array and calls
 * cypick_msgs__msg__RobotServerObservation__Sequence__init().
 * \param[in] size The size / capacity of the array.
 * \return The pointer to the initialized array if successful, otherwise NULL
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
cypick_msgs__msg__RobotServerObservation__Sequence *
cypick_msgs__msg__RobotServerObservation__Sequence__create(size_t size);

/// Destroy array of msg/RobotServerObservation messages.
/**
 * It calls
 * cypick_msgs__msg__RobotServerObservation__Sequence__fini()
 * on the array,
 * and frees the memory of the array.
 * \param[in,out] array The initialized array pointer.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
void
cypick_msgs__msg__RobotServerObservation__Sequence__destroy(cypick_msgs__msg__RobotServerObservation__Sequence * array);

/// Check for msg/RobotServerObservation message array equality.
/**
 * \param[in] lhs The message array on the left hand size of the equality operator.
 * \param[in] rhs The message array on the right hand size of the equality operator.
 * \return true if message arrays are equal in size and content, otherwise false.
 */
ROSIDL_GENERATOR_C_PUBLIC_cypick_msgs
bool
cypick_msgs__msg__RobotServerObservation__Sequence__are_equal(const cypick_msgs__msg__RobotServerObservation__Sequence * lhs, const cypick_msgs__msg__RobotServerObservation__Sequence * rhs);

/// Copy an array of msg/RobotServerObservation messages.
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
cypick_msgs__msg__RobotServerObservation__Sequence__copy(
  const cypick_msgs__msg__RobotServerObservation__Sequence * input,
  cypick_msgs__msg__RobotServerObservation__Sequence * output);

#ifdef __cplusplus
}
#endif

#endif  // CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__FUNCTIONS_H_
