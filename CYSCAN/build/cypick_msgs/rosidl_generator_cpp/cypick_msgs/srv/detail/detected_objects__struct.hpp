// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:srv/DetectedObjects.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__DETECTED_OBJECTS__STRUCT_HPP_
#define CYPICK_MSGS__SRV__DETAIL__DETECTED_OBJECTS__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__DetectedObjects_Request __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__DetectedObjects_Request __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct DetectedObjects_Request_
{
  using Type = DetectedObjects_Request_<ContainerAllocator>;

  explicit DetectedObjects_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->expected_width = 0.0f;
      this->expected_length = 0.0f;
      this->tolerance_pct = 0.0f;
      this->units = "";
    }
  }

  explicit DetectedObjects_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : units(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->expected_width = 0.0f;
      this->expected_length = 0.0f;
      this->tolerance_pct = 0.0f;
      this->units = "";
    }
  }

  // field types and members
  using _expected_width_type =
    float;
  _expected_width_type expected_width;
  using _expected_length_type =
    float;
  _expected_length_type expected_length;
  using _tolerance_pct_type =
    float;
  _tolerance_pct_type tolerance_pct;
  using _units_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _units_type units;

  // setters for named parameter idiom
  Type & set__expected_width(
    const float & _arg)
  {
    this->expected_width = _arg;
    return *this;
  }
  Type & set__expected_length(
    const float & _arg)
  {
    this->expected_length = _arg;
    return *this;
  }
  Type & set__tolerance_pct(
    const float & _arg)
  {
    this->tolerance_pct = _arg;
    return *this;
  }
  Type & set__units(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->units = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__DetectedObjects_Request
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__DetectedObjects_Request
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DetectedObjects_Request_ & other) const
  {
    if (this->expected_width != other.expected_width) {
      return false;
    }
    if (this->expected_length != other.expected_length) {
      return false;
    }
    if (this->tolerance_pct != other.tolerance_pct) {
      return false;
    }
    if (this->units != other.units) {
      return false;
    }
    return true;
  }
  bool operator!=(const DetectedObjects_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DetectedObjects_Request_

// alias to use template instance with default allocator
using DetectedObjects_Request =
  cypick_msgs::srv::DetectedObjects_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs


// Include directives for member types
// Member 'detections'
#include "cypick_msgs/msg/detail/detection__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__DetectedObjects_Response __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__DetectedObjects_Response __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct DetectedObjects_Response_
{
  using Type = DetectedObjects_Response_<ContainerAllocator>;

  explicit DetectedObjects_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit DetectedObjects_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : message(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  // field types and members
  using _success_type =
    bool;
  _success_type success;
  using _message_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _message_type message;
  using _detections_type =
    std::vector<cypick_msgs::msg::Detection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cypick_msgs::msg::Detection_<ContainerAllocator>>>;
  _detections_type detections;

  // setters for named parameter idiom
  Type & set__success(
    const bool & _arg)
  {
    this->success = _arg;
    return *this;
  }
  Type & set__message(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->message = _arg;
    return *this;
  }
  Type & set__detections(
    const std::vector<cypick_msgs::msg::Detection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cypick_msgs::msg::Detection_<ContainerAllocator>>> & _arg)
  {
    this->detections = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__DetectedObjects_Response
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__DetectedObjects_Response
    std::shared_ptr<cypick_msgs::srv::DetectedObjects_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DetectedObjects_Response_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    if (this->detections != other.detections) {
      return false;
    }
    return true;
  }
  bool operator!=(const DetectedObjects_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DetectedObjects_Response_

// alias to use template instance with default allocator
using DetectedObjects_Response =
  cypick_msgs::srv::DetectedObjects_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs

namespace cypick_msgs
{

namespace srv
{

struct DetectedObjects
{
  using Request = cypick_msgs::srv::DetectedObjects_Request;
  using Response = cypick_msgs::srv::DetectedObjects_Response;
};

}  // namespace srv

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__DETECTED_OBJECTS__STRUCT_HPP_
