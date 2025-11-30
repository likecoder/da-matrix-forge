cmake_minimum_required(VERSION 3.10)
project(MatrixForge VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加矩阵库（头文件库）
add_library(matrix INTERFACE)
target_include_directories(matrix INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})

# 添加示例程序
add_executable(matrix_example example.cpp)
target_link_libraries(matrix_example PRIVATE matrix)

# 安装规则
install(TARGETS matrix_example DESTINATION bin)
install(FILES matrix.h DESTINATION include)
