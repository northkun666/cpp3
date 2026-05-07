cmake_minimum_required(VERSION 3.30)
project(lib-math-x)
set(PROJECT_NAME lib-math-x)

include_directories(./private
                    ./public)


set(SRCS private/lib-math-x.cpp 
         public/lib-math-x.h)    
         
add_library(${PROJECT_NAME} SHARED ${SRCS})