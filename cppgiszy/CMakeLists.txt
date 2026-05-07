cmake_minimum_required(VERSION 3.30)
project(lib-math-cmake-solution)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)


add_subdirectory(lib-math)
add_subdirectory(lib-math-x)
add_subdirectory(use-lib-math)


