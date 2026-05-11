// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:msg/RobotServerObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__STRUCT_HPP_
#define CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'header'
#include "std_msgs/msg/detail/header__struct.hpp"
// Member 'target_pose'
#include "geometry_msgs/msg/detail/pose_stamped__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cypick_msgs__msg__RobotServerObservation __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__msg__RobotServerObservation __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct RobotServerObservation_
{
  using Type = RobotServerObservation_<ContainerAllocator>;

  explicit RobotServerObservation_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    target_pose(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_pose_valid = false;
    }
  }

  explicit RobotServerObservation_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    target_pose(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->target_pose_valid = false;
    }
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _target_pose_type =
    geometry_msgs::msg::PoseStamped_<ContainerAllocator>;
  _target_pose_type target_pose;
  using _target_pose_valid_type =
    bool;
  _target_pose_valid_type target_pose_valid;
  using _log_type =
    std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>>;
  _log_type log;

  // setters for named parameter idiom
  Type & set__header(
    const std_msgs::msg::Header_<ContainerAllocator> & _arg)
  {
    this->header = _arg;
    return *this;
  }
  Type & set__target_pose(
    const geometry_msgs::msg::PoseStamped_<ContainerAllocator> & _arg)
  {
    this->target_pose = _arg;
    return *this;
  }
  Type & set__target_pose_valid(
    const bool & _arg)
  {
    this->target_pose_valid = _arg;
    return *this;
  }
  Type & set__log(
    const std::vector<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>>> & _arg)
  {
    this->log = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__msg__RobotServerObservation
    std::shared_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__msg__RobotServerObservation
    std::shared_ptr<cypick_msgs::msg::RobotServerObservation_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const RobotServerObservation_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->target_pose != other.target_pose) {
      return false;
    }
    if (this->target_pose_valid != other.target_pose_valid) {
      return false;
    }
    if (this->log != other.log) {
      return false;
    }
    return true;
  }
  bool operator!=(const RobotServerObservation_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct RobotServerObservation_

// alias to use template instance with default allocator
using RobotServerObservation =
  cypick_msgs::msg::RobotServerObservation_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__ROBOT_SERVER_OBSERVATION__STRUCT_HPP_
