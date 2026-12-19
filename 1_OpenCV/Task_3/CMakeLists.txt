cmake_minimum_required(VERSION 3.10)

project(opencv)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})


add_executable(Task_1 src/armor_detector_impl.cpp)
set_target_properties(Task_1 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/armor_detector"
    )

target_link_libraries(Task_1 ${OpenCV_LIBS}) 

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV REQUIRED)

add_library(armor_detector_impl SHARED
    src/armor_detector_impl.cpp
)

target_include_directories(armor_detector_impl
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(armor_detector_impl
    PUBLIC ${OpenCV_LIBS}
)

target_compile_definitions(armor_detector_impl
    PRIVATE ARMOR_DETECTOR_IMPL_BUILD
)

set_target_properties(armor_detector_impl PROPERTIES
    OUTPUT_NAME armor_detector_impl
    POSITION_INDEPENDENT_CODE ON
)

option(BUILD_DETECTOR_TEST "Build a visual test executable" OFF)
if(BUILD_DETECTOR_TEST)
    add_executable(armor_detector_test test/test_detector.cpp)
    target_include_directories(armor_detector_test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${OpenCV_INCLUDE_DIRS}
    )
    target_link_libraries(armor_detector_test PRIVATE
        armor_detector_impl
        ${OpenCV_LIBS}
    )
endif()