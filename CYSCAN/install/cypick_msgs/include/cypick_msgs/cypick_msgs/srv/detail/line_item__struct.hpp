// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:srv/LineItem.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_HPP_
#define CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__LineItem_Request __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__LineItem_Request __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct LineItem_Request_
{
  using Type = LineItem_Request_<ContainerAllocator>;

  explicit LineItem_Request_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->sku = "";
      this->quantity = 0l;
      this->pick_current = 0l;
      this->pick_total = 0l;
      this->expected_width = 0.0f;
      this->expected_length = 0.0f;
      this->units = "";
      this->tolerance_pct = 0.0f;
      this->zpl_data_base64 = "";
      this->autobagger_mode = false;
    }
  }

  explicit LineItem_Request_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : sku(_alloc),
    units(_alloc),
    zpl_data_base64(_alloc)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->sku = "";
      this->quantity = 0l;
      this->pick_current = 0l;
      this->pick_total = 0l;
      this->expected_width = 0.0f;
      this->expected_length = 0.0f;
      this->units = "";
      this->tolerance_pct = 0.0f;
      this->zpl_data_base64 = "";
      this->autobagger_mode = false;
    }
  }

  // field types and members
  using _sku_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _sku_type sku;
  using _quantity_type =
    int32_t;
  _quantity_type quantity;
  using _pick_current_type =
    int32_t;
  _pick_current_type pick_current;
  using _pick_total_type =
    int32_t;
  _pick_total_type pick_total;
  using _expected_width_type =
    float;
  _expected_width_type expected_width;
  using _expected_length_type =
    float;
  _expected_length_type expected_length;
  using _units_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _units_type units;
  using _tolerance_pct_type =
    float;
  _tolerance_pct_type tolerance_pct;
  using _zpl_data_base64_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _zpl_data_base64_type zpl_data_base64;
  using _autobagger_mode_type =
    bool;
  _autobagger_mode_type autobagger_mode;

  // setters for named parameter idiom
  Type & set__sku(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->sku = _arg;
    return *this;
  }
  Type & set__quantity(
    const int32_t & _arg)
  {
    this->quantity = _arg;
    return *this;
  }
  Type & set__pick_current(
    const int32_t & _arg)
  {
    this->pick_current = _arg;
    return *this;
  }
  Type & set__pick_total(
    const int32_t & _arg)
  {
    this->pick_total = _arg;
    return *this;
  }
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
  Type & set__units(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->units = _arg;
    return *this;
  }
  Type & set__tolerance_pct(
    const float & _arg)
  {
    this->tolerance_pct = _arg;
    return *this;
  }
  Type & set__zpl_data_base64(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->zpl_data_base64 = _arg;
    return *this;
  }
  Type & set__autobagger_mode(
    const bool & _arg)
  {
    this->autobagger_mode = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::srv::LineItem_Request_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::LineItem_Request_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::LineItem_Request_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::LineItem_Request_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__LineItem_Request
    std::shared_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__LineItem_Request
    std::shared_ptr<cypick_msgs::srv::LineItem_Request_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const LineItem_Request_ & other) const
  {
    if (this->sku != other.sku) {
      return false;
    }
    if (this->quantity != other.quantity) {
      return false;
    }
    if (this->pick_current != other.pick_current) {
      return false;
    }
    if (this->pick_total != other.pick_total) {
      return false;
    }
    if (this->expected_width != other.expected_width) {
      return false;
    }
    if (this->expected_length != other.expected_length) {
      return false;
    }
    if (this->units != other.units) {
      return false;
    }
    if (this->tolerance_pct != other.tolerance_pct) {
      return false;
    }
    if (this->zpl_data_base64 != other.zpl_data_base64) {
      return false;
    }
    if (this->autobagger_mode != other.autobagger_mode) {
      return false;
    }
    return true;
  }
  bool operator!=(const LineItem_Request_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct LineItem_Request_

// alias to use template instance with default allocator
using LineItem_Request =
  cypick_msgs::srv::LineItem_Request_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs


#ifndef _WIN32
# define DEPRECATED__cypick_msgs__srv__LineItem_Response __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__srv__LineItem_Response __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace srv
{

// message struct
template<class ContainerAllocator>
struct LineItem_Response_
{
  using Type = LineItem_Response_<ContainerAllocator>;

  explicit LineItem_Response_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->success = false;
      this->message = "";
    }
  }

  explicit LineItem_Response_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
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
    cypick_msgs::srv::LineItem_Response_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::srv::LineItem_Response_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::LineItem_Response_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::srv::LineItem_Response_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__srv__LineItem_Response
    std::shared_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__srv__LineItem_Response
    std::shared_ptr<cypick_msgs::srv::LineItem_Response_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const LineItem_Response_ & other) const
  {
    if (this->success != other.success) {
      return false;
    }
    if (this->message != other.message) {
      return false;
    }
    return true;
  }
  bool operator!=(const LineItem_Response_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct LineItem_Response_

// alias to use template instance with default allocator
using LineItem_Response =
  cypick_msgs::srv::LineItem_Response_<std::allocator<void>>;

// constant definitions

}  // namespace srv

}  // namespace cypick_msgs

namespace cypick_msgs
{

namespace srv
{

struct LineItem
{
  using Request = cypick_msgs::srv::LineItem_Request;
  using Response = cypick_msgs::srv::LineItem_Response;
};

}  // namespace srv

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__SRV__DETAIL__LINE_ITEM__STRUCT_HPP_
