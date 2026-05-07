cmake_minimum_required(VERSION 3.30)
project(lib-math)
set(PROJECT_NAME lib-math)

include_directories(./private)
include_directories(./public)

set(SRCS public/lib-math.h
         private/lib-math.cpp
         )


add_library(${PROJECT_NAME} STATIC ${SRCS})