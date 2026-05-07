cmake_minimum_required(VERSION 3.21)
project(gcore)
set(CMAKE_CXX_STANDARD 17)
set(ROOT_DIR ${CMAKE_SOURCE_DIR})

# ========== 核心配置：指定编译输出目录 ==========
# 1. 可执行文件输出目录（Windows: .exe, Linux: 无后缀）
# 这里设置为 项目根目录/build/bin
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 2. 静态库输出目录（.a / .lib）
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 3. 动态库输出目录（.so / .dylib / .dll）
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

message(STATUS ${CMAKE_LIBRARY_OUTPUT_DIRECTORY})


add_subdirectory(gcore-geom)
add_subdirectory(gcore-vtdb)
add_subdirectory(gcore-vtdb-sqlite)

