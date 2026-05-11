// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:srv/PrintAndPick.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_HPP_
#define CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__PrintAndPick_Request __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__PrintAndPick_Request __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct PrintAndPick_Request_
{
  using Type = PrintAndPick_Request_<ContainerAllocator>;

  explicit PrintAndPick_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zpl_data = "";
    }
  }

  explicit PrintAndPick_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : zpl_data(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->zpl_data = "";
    }
  }

  // field types and members
  using _zpl_data_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _zpl_data_type zpl_data;

  // setters for named parameter idiom
  Type & set__zpl_data(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->zpl_data = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__PrintAndPick_Request
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__PrintAndPick_Request
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PrintAndPick_Request_ & other) const
  {
    if (this->zpl_data != other.zpl_data) {
      return false;
    }
    return true;
  }
  bool operator!=(const PrintAndPick_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PrintAndPick_Request_

// alias to use template instance with default allocator
using PrintAndPick_Request =
  cypick_msgs::srv::PrintAndPick_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__PrintAndPick_Response __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__PrintAndPick_Response __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct PrintAndPick_Response_
{
  using Type = PrintAndPick_Response_<ContainerAllocator>;

  explicit PrintAndPick_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit PrintAndPick_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__PrintAndPick_Response
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__PrintAndPick_Response
    std::shared_ptr<cypick_msgs::srv::PrintAndPick_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const PrintAndPick_Response_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const PrintAndPick_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct PrintAndPick_Response_

// alias to use template instance with default allocator
using PrintAndPick_Response =
  cypick_msgs::srv::PrintAndPick_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs

namespace cypick_msgs
{

namespace srv
{

struct PrintAndPick
{
  using Request = cypick_msgs::srv::PrintAndPick_Request;
  using Response = cypick_msgs::srv::PrintAndPick_Response;
};

}  // namespace srv

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__PRINT_AND_PICK__STRUCT_HPP_
