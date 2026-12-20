cmake_minimum_required(VERSION 3.10)

project(Task_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

include_directories(
    ${OpenCV_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/include
)

# 1. 编译动态库：不包含 main()
add_library(armor_detector_impl SHARED
    src/armor_detector_impl.cpp
)

target_link_libraries(armor_detector_impl
    ${OpenCV_LIBS}
)

# 2. 编译测试程序：使用包含 main() 的文件
add_executable(Task_1
    src/armor_detector.cpp
)

target_link_libraries(Task_1
    ${OpenCV_LIBS}
    armor_detector_impl
)

# 设置可执行文件输出位置
set_target_properties(Task_1 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY
    ${PROJECT_BINARY_DIR}/armor_detector
)