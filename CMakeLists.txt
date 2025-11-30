cmake_minimum_required(VERSION 3.10)

# 项目名称和版本
project(MatrixForge VERSION 1.0)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加矩阵库的头文件
include_directories(${PROJECT_SOURCE_DIR})

# 添加可执行文件
add_executable(MatrixForge main.cpp)

# 安装目标
install(TARGETS MatrixForge DESTINATION bin)
install(FILES matrix.hpp DESTINATION include)