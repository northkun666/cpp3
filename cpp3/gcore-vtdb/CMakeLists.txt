cmake_minimum_required(VERSION 3.27)
project(gcore-vtdb)
set(PROJECT_NAME gcore-vtdb)
set(PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_definitions(
    -DGCORE_VTDB_EXPORTS
)
set(SRCS private/GFieldDefn.cpp
         private/GFieldValue.cpp
         private/GVectorDataCommand.cpp
         private/GVectorDataLayer.cpp         
         private/GVectorDataLayerDefn.cpp
         private/GVectorDataSource.cpp

         public/GFieldDefn.h
         public/GFieldValue.h
         public/GVectorDataCommand.h
         public/GVectorDataLayer.h         
         public/GVectorDataLayerDefn.h
         public/GVectorDataSource.h
)

include_directories(${PROJECT_DIR}/private
                    ${PROJECT_DIR}/public
                    ../common
                    ../gcore-geom/public
                    )

add_library(${PROJECT_NAME} SHARED ${SRCS})