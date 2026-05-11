// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:msg/Detection.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_HPP_

#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "rosidl_runtime_cpp/bounded_vector.hpp"
#include "rosidl_runtime_cpp/message_initialization.hpp"


// Include directives for member types
// Member 'pose'
#include "geometry_msgs/msg/detail/pose__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cypick_msgs__msg__Detection __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__msg__Detection __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct Detection_
{
  using Type = Detection_<ContainerAllocator>;

  explicit Detection_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : pose(_init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->class_id = "";
      this->confidence = 0.0f;
      this->rect_x = 0l;
      this->rect_y = 0l;
      this->rect_width = 0l;
      this->rect_height = 0l;
      this->center_x = 0.0f;
      this->center_y = 0.0f;
      this->depth = 0.0f;
      this->flatness_score = 0.0f;
      this->normal_score = 0.0f;
      this->base_x = 0.0f;
      this->base_y = 0.0f;
      this->base_z = 0.0f;
      this->physical_width = 0.0f;
      this->physical_height = 0.0f;
    }
  }

  explicit Detection_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : class_id(_alloc),
    pose(_alloc, _init)
  {
    if (rosidl_runtime_cpp::MessageInitialization::ALL == _init ||
      rosidl_runtime_cpp::MessageInitialization::ZERO == _init)
    {
      this->class_id = "";
      this->confidence = 0.0f;
      this->rect_x = 0l;
      this->rect_y = 0l;
      this->rect_width = 0l;
      this->rect_height = 0l;
      this->center_x = 0.0f;
      this->center_y = 0.0f;
      this->depth = 0.0f;
      this->flatness_score = 0.0f;
      this->normal_score = 0.0f;
      this->base_x = 0.0f;
      this->base_y = 0.0f;
      this->base_z = 0.0f;
      this->physical_width = 0.0f;
      this->physical_height = 0.0f;
    }
  }

  // field types and members
  using _class_id_type =
    std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>>;
  _class_id_type class_id;
  using _confidence_type =
    float;
  _confidence_type confidence;
  using _rect_x_type =
    int32_t;
  _rect_x_type rect_x;
  using _rect_y_type =
    int32_t;
  _rect_y_type rect_y;
  using _rect_width_type =
    int32_t;
  _rect_width_type rect_width;
  using _rect_height_type =
    int32_t;
  _rect_height_type rect_height;
  using _center_x_type =
    float;
  _center_x_type center_x;
  using _center_y_type =
    float;
  _center_y_type center_y;
  using _depth_type =
    float;
  _depth_type depth;
  using _flatness_score_type =
    float;
  _flatness_score_type flatness_score;
  using _normal_score_type =
    float;
  _normal_score_type normal_score;
  using _base_x_type =
    float;
  _base_x_type base_x;
  using _base_y_type =
    float;
  _base_y_type base_y;
  using _base_z_type =
    float;
  _base_z_type base_z;
  using _physical_width_type =
    float;
  _physical_width_type physical_width;
  using _physical_height_type =
    float;
  _physical_height_type physical_height;
  using _pose_type =
    geometry_msgs::msg::Pose_<ContainerAllocator>;
  _pose_type pose;

  // setters for named parameter idiom
  Type & set__class_id(
    const std::basic_string<char, std::char_traits<char>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<char>> & _arg)
  {
    this->class_id = _arg;
    return *this;
  }
  Type & set__confidence(
    const float & _arg)
  {
    this->confidence = _arg;
    return *this;
  }
  Type & set__rect_x(
    const int32_t & _arg)
  {
    this->rect_x = _arg;
    return *this;
  }
  Type & set__rect_y(
    const int32_t & _arg)
  {
    this->rect_y = _arg;
    return *this;
  }
  Type & set__rect_width(
    const int32_t & _arg)
  {
    this->rect_width = _arg;
    return *this;
  }
  Type & set__rect_height(
    const int32_t & _arg)
  {
    this->rect_height = _arg;
    return *this;
  }
  Type & set__center_x(
    const float & _arg)
  {
    this->center_x = _arg;
    return *this;
  }
  Type & set__center_y(
    const float & _arg)
  {
    this->center_y = _arg;
    return *this;
  }
  Type & set__depth(
    const float & _arg)
  {
    this->depth = _arg;
    return *this;
  }
  Type & set__flatness_score(
    const float & _arg)
  {
    this->flatness_score = _arg;
    return *this;
  }
  Type & set__normal_score(
    const float & _arg)
  {
    this->normal_score = _arg;
    return *this;
  }
  Type & set__base_x(
    const float & _arg)
  {
    this->base_x = _arg;
    return *this;
  }
  Type & set__base_y(
    const float & _arg)
  {
    this->base_y = _arg;
    return *this;
  }
  Type & set__base_z(
    const float & _arg)
  {
    this->base_z = _arg;
    return *this;
  }
  Type & set__physical_width(
    const float & _arg)
  {
    this->physical_width = _arg;
    return *this;
  }
  Type & set__physical_height(
    const float & _arg)
  {
    this->physical_height = _arg;
    return *this;
  }
  Type & set__pose(
    const geometry_msgs::msg::Pose_<ContainerAllocator> & _arg)
  {
    this->pose = _arg;
    return *this;
  }

  // constant declarations

  // pointer types
  using RawPtr =
    cypick_msgs::msg::Detection_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::msg::Detection_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::msg::Detection_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::msg::Detection_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::Detection_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::Detection_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::Detection_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::Detection_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::msg::Detection_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::msg::Detection_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__msg__Detection
    std::shared_ptr<cypick_msgs::msg::Detection_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__msg__Detection
    std::shared_ptr<cypick_msgs::msg::Detection_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const Detection_ & other) const
  {
    if (this->class_id != other.class_id) {
      return false;
    }
    if (this->confidence != other.confidence) {
      return false;
    }
    if (this->rect_x != other.rect_x) {
      return false;
    }
    if (this->rect_y != other.rect_y) {
      return false;
    }
    if (this->rect_width != other.rect_width) {
      return false;
    }
    if (this->rect_height != other.rect_height) {
      return false;
    }
    if (this->center_x != other.center_x) {
      return false;
    }
    if (this->center_y != other.center_y) {
      return false;
    }
    if (this->depth != other.depth) {
      return false;
    }
    if (this->flatness_score != other.flatness_score) {
      return false;
    }
    if (this->normal_score != other.normal_score) {
      return false;
    }
    if (this->base_x != other.base_x) {
      return false;
    }
    if (this->base_y != other.base_y) {
      return false;
    }
    if (this->base_z != other.base_z) {
      return false;
    }
    if (this->physical_width != other.physical_width) {
      return false;
    }
    if (this->physical_height != other.physical_height) {
      return false;
    }
    if (this->pose != other.pose) {
      return false;
    }
    return true;
  }
  bool operator!=(const Detection_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct Detection_

// alias to use template instance with default allocator
using Detection =
  cypick_msgs::msg::Detection_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION__STRUCT_HPP_
