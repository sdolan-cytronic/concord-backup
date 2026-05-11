cmake_minimum_required(VERSION 3.8)
project(cypick_msgs)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(std_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(rosidl_default_generators REQUIRED)

# Generate messages and services
rosidl_generate_interfaces(${PROJECT_NAME}
  "msg/Detection.msg"
  "msg/GripQuality.msg"
  "msg/DetectionObservation.msg"
  "msg/RobotServerObservation.msg"
  "msg/BestPickObservation.msg"
  "msg/PickerState.msg"
  "srv/DetectedObjects.srv"
  "srv/BestPick.srv"
  "srv/LineItem.srv"
  "srv/MoveRobot.srv"
  "srv/PrintAndPick.srv"
  "srv/ResolveError.srv"
  "srv/SetZPLData.srv"
  DEPENDENCIES std_msgs geometry_msgs sensor_msgs builtin_interfaces
)

ament_package()