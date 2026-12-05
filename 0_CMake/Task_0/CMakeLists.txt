cmake_minimum_required(VERSION 3.10)

project(point_stats LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(core_lib modules/core/src/point.cpp;modules/core/src/vec_math.cpp)

add_library(io_lib modules/io/src/loader.cpp;modules/io/src/printer.cpp)
target_link_libraries(io_lib PRIVATE core_lib)

add_library(stats_lib modules/stats/src/bounding_box.cpp;modules/stats/src/summary.cpp)
target_link_libraries(stats_lib PRIVATE core_lib)

add_executable(analyzer apps/analyzer/main.cpp)
target_link_libraries(analyzer PRIVATE io_lib stats_lib)

add_executable(validator apps/validator/main.cpp)
target_link_libraries(validator PRIVATE io_lib)
