cmake_minimum_required(VERSION 3.27)
project(gcore-vtdb-sqlite)
set(PROJECT_NAME gcore-vtdb-sqlite)
set(PROJECT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

#find_package(SQLite3 REQUIRED)

add_definitions(
    -DGCORE_VTDB_SQLITE_EXPORTS
)
set(SRCS    ./public/gcore-vtdb-sqlite.h
            ./private/sqlite/GVectorDataSourceSQLite.cpp
            ./private/sqlite/GVectorDataSourceSQLite.h
            ./private/sqlite/GVectorDataQuerySQLite.h
            ./private/sqlite/GVectorDataInsertSQLite.h
            ./private/sqlite/GVectorDataInsertSQLite.cpp
            ./private/sqlite/sqliteInclude.h
            ./private/sqlite/GSqlHelper.h
            ./private/sqlite/GVectorDataQuerySQLite.cpp
            ./private/sqlite/GVectorDataLayerSQLite.cpp
            ./private/sqlite/GVectorDataLayerSQLite.h
            ./private/sqlite/sqlite3/sqlite3.c
            ./private/rtree/GRtDefs.h
            ./private/rtree/GRtLeaf.h
            ./private/rtree/HilbertCurve.h
            ./private/rtree/GRtIndex.cpp
            ./private/rtree/GQIndex.cpp
            ./private/rtree/GRtNode.h
            ./private/rtree/GRtree.h
            ./private/rtree/HilbertCurve.cpp
            ./private/rtree/GRtNode.cpp
            ./private/rtree/GRtVisitor.h
            ./private/rtree/GRtree.cpp
            ./private/rtree/GRtHelper.h
            ./private/rtree/GQindex.h
            ./private/rtree/GRtIndex.h
            ./private/rtree/GRtLeaf.cpp

)

set(AGG_SRCS    ./private/agg/agg2d/agg2d.h 
                ./private/agg/agg2d/agg2d.cpp
                ./private/agg/src/agg_arc.cpp                   
                ./private/agg/src/agg_trans_affine.cpp
                ./private/agg/src/agg_arrowhead.cpp             
                ./private/agg/src/agg_trans_double_path.cpp
                ./private/agg/src/agg_bezier_arc.cpp            
                ./private/agg/src/agg_trans_single_path.cpp
                ./private/agg/src/agg_bspline.cpp               
                ./private/agg/src/agg_trans_warp_magnifier.cpp
                ./private/agg/src/agg_color_rgba.cpp            
                ./private/agg/src/agg_vcgen_bspline.cpp
                ./private/agg/src/agg_curves.cpp                
                ./private/agg/src/agg_vcgen_contour.cpp
                ./private/agg/src/agg_embedded_raster_fonts.cpp 
                ./private/agg/src/agg_vcgen_dash.cpp
                ./private/agg/src/agg_gsv_text.cpp              
                ./private/agg/src/agg_vcgen_markers_term.cpp
                ./private/agg/src/agg_image_filters.cpp         
                ./private/agg/src/agg_vcgen_smooth_poly1.cpp
                ./private/agg/src/agg_line_aa_basics.cpp        
                ./private/agg/src/agg_vcgen_stroke.cpp
                ./private/agg/src/agg_line_profile_aa.cpp       
                ./private/agg/src/agg_vpgen_clip_polygon.cpp
                ./private/agg/src/agg_rounded_rect.cpp          
                ./private/agg/src/agg_vpgen_clip_polyline.cpp
                ./private/agg/src/agg_sqrt_tables.cpp           
                ./private/agg/src/agg_vpgen_segmentator.cpp
)

include_directories(./private/rtree
                    ./private/sqlite
                    ./private/sqlite/sqlite3
                    ./private
                    ./public
                    ../common
                    ../gcore-geom/public
                    ../gcore-vtdb/public
                    )

include_directories(./private/agg/src
                    ./private/agg/include
                    ./private/agg/agg2d
                    ./private/agg/font_freetype
                    ./private/agg/font_win32_tt)
            

add_library(${PROJECT_NAME} SHARED ${SRCS} ${AGG_SRCS})

target_link_libraries(${PROJECT_NAME}
                      #SQLite::SQLite3
                      gcore-geom
                      gcore-vtdb
                      )

add_executable(vtdb-sqlite-test vtdb-sqlite-test.cpp)
target_link_libraries(vtdb-sqlite-test ${PROJECT_NAME})
target_link_libraries(vtdb-sqlite-test gcore-geom)

find_package(GDAL REQUIRED)
add_executable(vtdb-sqlite-from-ogr vtdb-sqlite-from-ogr.cpp)
target_link_libraries(vtdb-sqlite-from-ogr GDAL::GDAL)
target_link_libraries(vtdb-sqlite-from-ogr gcore-vtdb-sqlite)

add_executable(dump-vtdb-sqlite dump-vtdb-sqlite.cpp)
target_link_libraries(dump-vtdb-sqlite gcore-vtdb-sqlite)
