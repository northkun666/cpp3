cmake_minimum_required(VERSION 3.30)
project(use-lib-math)
set(PROJECT_NAME use-lib-math)


set(SRCS hello-world-cmake.cpp)

include_directories(../lib-math/public)
include_directories(../lib-math-x/public)

add_executable(${PROJECT_NAME} ${SRCS})
target_link_libraries(${PROJECT_NAME} lib-math lib-math-x)