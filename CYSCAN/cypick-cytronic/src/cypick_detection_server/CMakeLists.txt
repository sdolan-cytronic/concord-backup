cmake_minimum_required(VERSION 3.8)
project(cypick_detection_server)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(tf2_ros REQUIRED)
find_package(tf2_geometry_msgs REQUIRED)
find_package(cv_bridge REQUIRED)
find_package(cypick_msgs REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(OpenCV REQUIRED)

# System libs (not ament-discoverable)
find_package(PkgConfig REQUIRED)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)
find_package(CURL REQUIRED)

include_directories(include ${OpenCV_INCLUDE_DIRS} ${JSONCPP_INCLUDE_DIRS})

add_executable(detection_server_node
  src/main.cpp
  src/detection_server_node.cpp
)

ament_target_dependencies(detection_server_node
  rclcpp std_msgs sensor_msgs geometry_msgs
  tf2 tf2_ros tf2_geometry_msgs
  cv_bridge cypick_msgs rcl_interfaces
)

target_link_libraries(detection_server_node
  ${OpenCV_LIBS}
  ${JSONCPP_LIBRARIES}
  CURL::libcurl
)

install(TARGETS detection_server_node DESTINATION lib/${PROJECT_NAME})

ament_package()
