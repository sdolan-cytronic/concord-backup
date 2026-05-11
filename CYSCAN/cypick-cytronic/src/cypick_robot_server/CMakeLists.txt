cmake_minimum_required(VERSION 3.8)
project(cypick_robot_server)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(cypick_msgs REQUIRED)
find_package(rcl_interfaces REQUIRED)

include_directories(include)

add_executable(robot_server_node
  src/main.cpp
  src/robot_server_node.cpp
  src/urscript_generator.cpp
  src/dashboard_client.cpp
)
ament_target_dependencies(robot_server_node
  rclcpp std_msgs std_srvs geometry_msgs cypick_msgs rcl_interfaces
)

install(TARGETS robot_server_node DESTINATION lib/${PROJECT_NAME})
ament_package()
