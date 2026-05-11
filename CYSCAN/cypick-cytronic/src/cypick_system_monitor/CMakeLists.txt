cmake_minimum_required(VERSION 3.14)
project(cypick_system_monitor)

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
find_package(cypick_msgs REQUIRED)
find_package(rcl_interfaces REQUIRED)
find_package(Boost REQUIRED COMPONENTS system thread)

# ---------------------------------------------------------------
# ur_rtde: prefer system install, fall back to FetchContent build.
# To install system-wide:  sudo add-apt-repository ppa:sdurobotics/ur-rtde
#                          sudo apt install librtde-dev
# Otherwise FetchContent will clone + build it during first build.
# ---------------------------------------------------------------
find_package(ur_rtde QUIET)

if(NOT ur_rtde_FOUND)
  message(STATUS "ur_rtde not found system-wide; fetching from upstream...")
  include(FetchContent)
  FetchContent_Declare(ur_rtde
    GIT_REPOSITORY https://gitlab.com/sdurobotics/ur_rtde.git
    GIT_TAG v1.5.7
    GIT_SHALLOW TRUE
  )
  set(PYTHON_BINDINGS OFF CACHE BOOL "Disable ur_rtde Python bindings" FORCE)
  set(BUILD_EXAMPLES  OFF CACHE BOOL "Disable ur_rtde examples"        FORCE)
  set(BUILD_TESTS     OFF CACHE BOOL "Disable ur_rtde tests"           FORCE)
  FetchContent_MakeAvailable(ur_rtde)
  set(UR_RTDE_LIBRARIES rtde)
  set(UR_RTDE_INCLUDE_DIRS ${ur_rtde_SOURCE_DIR}/include)
else()
  set(UR_RTDE_LIBRARIES ur_rtde::rtde)
  set(UR_RTDE_INCLUDE_DIRS "")
endif()

include_directories(include ${UR_RTDE_INCLUDE_DIRS})

add_executable(system_monitor_node
  src/main.cpp
  src/system_monitor_node.cpp
)

ament_target_dependencies(system_monitor_node
  rclcpp std_msgs sensor_msgs geometry_msgs
  tf2 tf2_ros cypick_msgs rcl_interfaces
)

target_link_libraries(system_monitor_node
  ${UR_RTDE_LIBRARIES}
  Boost::system
  Boost::thread
)

install(TARGETS system_monitor_node DESTINATION lib/${PROJECT_NAME})

ament_package()
