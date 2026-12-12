cmake_minimum_required(VERSION 3.10)

project(opencv)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})


add_executable(Task_1 src/part1_sign_detection.cpp)
set_target_properties(Task_1 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/part1_sign_detection"
    )

target_link_libraries(Task_1 ${OpenCV_LIBS}) 