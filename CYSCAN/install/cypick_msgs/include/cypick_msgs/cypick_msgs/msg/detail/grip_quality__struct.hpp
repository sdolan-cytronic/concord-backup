// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:msg/GripQuality.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_HPP_
#define CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__msg__GripQuality __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__msg__GripQuality __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct GripQuality_
{
  using Type = GripQuality_<ContainerAllocator>;

  explicit GripQuality_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->quality = 0;
    }
  }

  explicit GripQuality_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    (void)_alloc;
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->quality = 0;
    }
  }

  // field types and members
  using _quality_type =
    uint8_t;
  _quality_type quality;

  // setters for named parameter idiom
  Type & set__quality(
    const uint8_t & _arg)
  {
    this->quality = _arg;
    return *this;
  }

  // constant declarations
  static constexpr uint8_t NO_GRIP =
    0u;
  static constexpr uint8_t PARTIAL_GRIP =
    1u;
  static constexpr uint8_t GOOD_GRIP =
    3u;

  // pointer types
  using RawPtr =
    cypick_msgs::msg::GripQuality_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::msg::GripQuality_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::GripQuality_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::GripQuality_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__msg__GripQuality
    std::shared_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__msg__GripQuality
    std::shared_ptr<cypick_msgs::msg::GripQuality_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const GripQuality_ & other) const
  {
    if (this->quality != other.quality) {
      return false;
    }
    return true;
  }
  bool operator!=(const GripQuality_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct GripQuality_

// alias to use template instance with default allocator
using GripQuality =
  cypick_msgs::msg::GripQuality_<std::allocator<void>>;

// constant definitions
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t GripQuality_<ContainerAllocator>::NO_GRIP;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t GripQuality_<ContainerAllocator>::PARTIAL_GRIP;
#endif  // __cplusplus < 201703L
#if __cplusplus < 201703L
// static constexpr member variable definitions are only needed in C++14 and below, deprecated in C++17
template<typename ContainerAllocator>
constexpr uint8_t GripQuality_<ContainerAllocator>::GOOD_GRIP;
#endif  // __cplusplus < 201703L

}  // namespace msg

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__GRIP_QUALITY__STRUCT_HPP_
