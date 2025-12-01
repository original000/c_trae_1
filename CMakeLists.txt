cmake_minimum_required(VERSION 3.10)

# 项目名称
project(ExpressionTemplateMathLibrary)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 优化选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -ffast-math")

# 添加可执行文件
add_executable(main main.cpp)

# 链接数学库
target_link_libraries(main m)
