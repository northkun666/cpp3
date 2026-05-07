#include "GGeometry.h"
#include "FileUtils.h"
int main()
{
    auto geom = gcore::GGeometry::CreateFromWKT("POINT(10 10)"); 
    geom = gcore::GGeometry::CreateFromWKT("LINESTRING(0 0,10 10)");
    geom = gcore::GGeometry::CreateFromWKT("POLYGON((0 0,10 0,10 10,0 10,0 0),(0 0,10 0,10 10,0 10,0 0))");
    geom = gcore::GGeometry::CreateFromWKT("MULTIPOINT(0 0,10 10)");
    geom = gcore::GGeometry::CreateFromWKT("MULTILINESTRING((0 0,10 10),(10 10,20 20))");
    geom = gcore::GGeometry::CreateFromWKT("MULTIPOLYGON(((0 0,10 0,10 10,0 10,0 0),(0 0,10 0,10 10,0 10,0 0)),((10 10,20 10,20 20,10 20,10 10)))");

    gcore::GMemoWriteFile memo_w("test.bin");
    gcore::GGeometry::SaveToStream(geom,&memo_w);

    gcore::GMemoReadFile memo_r(memo_w.Buffer,memo_w.BufferSize,"test.bin");
    geom = gcore::GGeometry::CreateFromStream(&memo_r);


    return 0;
}