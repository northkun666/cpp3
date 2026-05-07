project(gcore-geom)
set(PROJECT_NAME gcore-geom)

set(PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_definitions(
    -DGCORE_GEOM_EXPORTS
)

include_directories(../common)
include_directories(./private)
include_directories(./public)

set(SRCS
    private/GGeometry.cpp
    private/GPoint.cpp
    private/GLineString.cpp
    private/GLinearRing.cpp
    private/GPolygon.cpp
    private/GMultiGeometry.cpp

    public/GGeometry.h
    public/GPoint.h
    public/GLineString.h
    public/GLinearRing.h
    public/GPolygon.h
    public/GMultiGeometry.h
)

add_library(${PROJECT_NAME} SHARED ${SRCS})

add_executable(test_geom geom-test.cpp)
target_link_libraries(test_geom ${PROJECT_NAME})