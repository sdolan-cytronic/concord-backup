cmake_minimum_required(VERSION 3.14)
project(cypick_api_node)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(std_srvs REQUIRED)
find_package(cypick_msgs REQUIRED)
find_package(Threads REQUIRED)

find_package(PkgConfig REQUIRED)
pkg_check_modules(JSONCPP REQUIRED jsoncpp)
find_package(CURL REQUIRED)

# cpp-httplib (single-header HTTP server) — fetched if not on system.
find_path(CPP_HTTPLIB_INCLUDE_DIR httplib.h)
if(NOT CPP_HTTPLIB_INCLUDE_DIR)
  message(STATUS "cpp-httplib not found system-wide; fetching v0.15.3...")
  include(FetchContent)
  FetchContent_Declare(cpp_httplib
    GIT_REPOSITORY https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.15.3
    GIT_SHALLOW TRUE
  )
  # cpp-httplib is header-only — populate the source but DO NOT
  # add_subdirectory(). Its CMakeLists adds install() rules that confuse
  # ament_cmake_symlink_install, and we don't need a library target.
  FetchContent_GetProperties(cpp_httplib)
  if(NOT cpp_httplib_POPULATED)
    FetchContent_Populate(cpp_httplib)
  endif()
  set(CPP_HTTPLIB_INCLUDE_DIR ${cpp_httplib_SOURCE_DIR})
endif()

include_directories(include ${JSONCPP_INCLUDE_DIRS} ${CPP_HTTPLIB_INCLUDE_DIR})

add_executable(api_node
  src/main.cpp
  src/api_node.cpp
)

ament_target_dependencies(api_node
  rclcpp std_msgs std_srvs cypick_msgs
)

target_link_libraries(api_node
  ${JSONCPP_LIBRARIES}
  CURL::libcurl
  Threads::Threads
)

install(TARGETS api_node DESTINATION lib/${PROJECT_NAME})

ament_package()
