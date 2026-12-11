cmake_minimum_required(VERSION 3.16)
project(EquipmentManager CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 头文件都使用 #include <xxx.hpp> 形式，因此把源码目录加入头文件搜索路径
add_executable(test test.cpp)
target_include_directories(test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
