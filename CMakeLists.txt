# CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称
project(MatrixForge)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加编译选项
if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

# 创建库（如果需要作为库使用）
# add_library(matrix_lib STATIC matrix.h matrix_exception.h)
# target_include_directories(matrix_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 创建可执行文件
add_executable(matrix_demo main.cpp)

# 包含头文件目录
target_include_directories(matrix_demo PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# 如果需要链接库（对于此项目可能不需要）
# target_link_libraries(matrix_demo PRIVATE matrix_lib)

# 安装规则（可选）
# install(TARGETS matrix_demo RUNTIME DESTINATION bin)
# install(FILES matrix.h matrix_exception.h DESTINATION include)

# 打印信息
message(STATUS "Matrix Forge 项目配置完成")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "编译器: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")