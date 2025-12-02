cmake_minimum_required(VERSION 3.10)

project(SuffixAutomaton)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(suffix_automaton main.cpp SuffixAutomaton_new.cpp)

# 头文件目录
include_directories(${PROJECT_SOURCE_DIR})

# 编译选项
target_compile_options(suffix_automaton PRIVATE -Wall -Wextra -pedantic -Werror)