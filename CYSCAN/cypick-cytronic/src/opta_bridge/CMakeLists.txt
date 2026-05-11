cmake_minimum_required(VERSION 3.8)
project(opta_bridge)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(bin_present_node src/bin_present_node.cpp)
ament_target_dependencies(bin_present_node rclcpp std_msgs)

install(TARGETS bin_present_node DESTINATION lib/${PROJECT_NAME})

ament_package()
