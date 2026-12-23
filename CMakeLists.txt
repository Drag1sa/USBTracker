cmake_minimum_required(VERSION 3.16)
project(USBTracker)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(USBTracker main.cpp)

target_link_libraries(USBTracker PRIVATE udev)