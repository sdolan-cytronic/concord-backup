cmake_minimum_required(VERSION 3.8)
project(cypick_picker)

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

find_package(PkgConfig REQUIRED)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)
find_package(CURL REQUIRED)

include_directories(include ${JSONCPP_INCLUDE_DIRS})

add_executable(picker_node
  src/main.cpp
  src/picker_node.cpp
)

ament_target_dependencies(picker_node
  rclcpp std_msgs std_srvs geometry_msgs cypick_msgs
)

target_link_libraries(picker_node
  ${JSONCPP_LIBRARIES}
  CURL::libcurl
)

install(TARGETS picker_node DESTINATION lib/${PROJECT_NAME})

ament_package()
