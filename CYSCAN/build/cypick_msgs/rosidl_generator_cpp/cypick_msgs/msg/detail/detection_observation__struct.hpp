// generated from rosidl_generator_cpp/resource/idl__struct.hpp.em
// with input from cypick_msgs:msg/DetectionObservation.idl
// generated code does not contain a copyright notice

#ifndef CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_HPP_
#define CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_HPP_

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
// Member 'detections'
#include "cypick_msgs/msg/detail/detection__struct.hpp"
// Member 'color_image'
#include "sensor_msgs/msg/detail/image__struct.hpp"
// Member 'depth_cloud'
#include "sensor_msgs/msg/detail/point_cloud2__struct.hpp"

#ifndef _WIN32
# define DEPRECATED__cypick_msgs__msg__DetectionObservation __attribute__((deprecated))
#else
# define DEPRECATED__cypick_msgs__msg__DetectionObservation __declspec(deprecated)
#endif

namespace cypick_msgs
{

namespace msg
{

// message struct
template<class ContainerAllocator>
struct DetectionObservation_
{
  using Type = DetectionObservation_<ContainerAllocator>;

  explicit DetectionObservation_(rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_init),
    color_image(_init),
    depth_cloud(_init)
  {
    (void)_init;
  }

  explicit DetectionObservation_(const ContainerAllocator & _alloc, rosidl_runtime_cpp::MessageInitialization _init = rosidl_runtime_cpp::MessageInitialization::ALL)
  : header(_alloc, _init),
    color_image(_alloc, _init),
    depth_cloud(_alloc, _init)
  {
    (void)_init;
  }

  // field types and members
  using _header_type =
    std_msgs::msg::Header_<ContainerAllocator>;
  _header_type header;
  using _detections_type =
    std::vector<cypick_msgs::msg::Detection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cypick_msgs::msg::Detection_<ContainerAllocator>>>;
  _detections_type detections;
  using _color_image_type =
    sensor_msgs::msg::Image_<ContainerAllocator>;
  _color_image_type color_image;
  using _depth_cloud_type =
    sensor_msgs::msg::PointCloud2_<ContainerAllocator>;
  _depth_cloud_type depth_cloud;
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
  Type & set__detections(
    const std::vector<cypick_msgs::msg::Detection_<ContainerAllocator>, typename std::allocator_traits<ContainerAllocator>::template rebind_alloc<cypick_msgs::msg::Detection_<ContainerAllocator>>> & _arg)
  {
    this->detections = _arg;
    return *this;
  }
  Type & set__color_image(
    const sensor_msgs::msg::Image_<ContainerAllocator> & _arg)
  {
    this->color_image = _arg;
    return *this;
  }
  Type & set__depth_cloud(
    const sensor_msgs::msg::PointCloud2_<ContainerAllocator> & _arg)
  {
    this->depth_cloud = _arg;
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
    cypick_msgs::msg::DetectionObservation_<ContainerAllocator> *;
  using ConstRawPtr =
    const cypick_msgs::msg::DetectionObservation_<ContainerAllocator> *;
  using SharedPtr =
    std::shared_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator>>;
  using ConstSharedPtr =
    std::shared_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator> const>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::DetectionObservation_<ContainerAllocator>>>
  using UniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator>, Deleter>;

  using UniquePtr = UniquePtrWithDeleter<>;

  template<typename Deleter = std::default_delete<
      cypick_msgs::msg::DetectionObservation_<ContainerAllocator>>>
  using ConstUniquePtrWithDeleter =
    std::unique_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator> const, Deleter>;
  using ConstUniquePtr = ConstUniquePtrWithDeleter<>;

  using WeakPtr =
    std::weak_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator>>;
  using ConstWeakPtr =
    std::weak_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator> const>;

  // pointer types similar to ROS 1, use SharedPtr / ConstSharedPtr instead
  // NOTE: Can't use 'using' here because GNU C++ can't parse attributes properly
  typedef DEPRECATED__cypick_msgs__msg__DetectionObservation
    std::shared_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator>>
    Ptr;
  typedef DEPRECATED__cypick_msgs__msg__DetectionObservation
    std::shared_ptr<cypick_msgs::msg::DetectionObservation_<ContainerAllocator> const>
    ConstPtr;

  // comparison operators
  bool operator==(const DetectionObservation_ & other) const
  {
    if (this->header != other.header) {
      return false;
    }
    if (this->detections != other.detections) {
      return false;
    }
    if (this->color_image != other.color_image) {
      return false;
    }
    if (this->depth_cloud != other.depth_cloud) {
      return false;
    }
    if (this->log != other.log) {
      return false;
    }
    return true;
  }
  bool operator!=(const DetectionObservation_ & other) const
  {
    return !this->operator==(other);
  }
};  // struct DetectionObservation_

// alias to use template instance with default allocator
using DetectionObservation =
  cypick_msgs::msg::DetectionObservation_<std::allocator<void>>;

// constant definitions

}  // namespace msg

}  // namespace cypick_msgs

#endif  // CYPICK_MSGS__MSG__DETAIL__DETECTION_OBSERVATION__STRUCT_HPP_
