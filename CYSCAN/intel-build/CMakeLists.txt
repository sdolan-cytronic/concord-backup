cmake_minimum_required(VERSION 3.14)
project(intel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(CURL REQUIRED)

add_executable(intel src/main.cpp src/camera.cpp src/uploader.cpp src/serial.cpp)

target_include_directories(intel PRIVATE include)
target_link_libraries(intel PRIVATE
    realsense2
    ${OpenCV_LIBS}
    CURL::libcurl
    pthread
)

install(TARGETS intel DESTINATION bin)
