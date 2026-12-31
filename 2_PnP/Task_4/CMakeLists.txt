cmake_minimum_required(VERSION 3.10)

project(opencv)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})


add_executable(pnp_solver src/pnp_solver.cpp)

target_link_libraries(pnp_solver ${OpenCV_LIBS}) 