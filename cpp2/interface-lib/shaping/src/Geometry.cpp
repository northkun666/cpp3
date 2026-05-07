#include "Point.h"
#include "Line.h"
#include "Rect.h"
#include "Circle.h"
using namespace shaping;
SHAPING_API
shaping::Geometry* createGeometry(shaping::Geometry::eType type, const char* argv)
{
	if (type == Geometry::POINT)
	{
		double x, y;
		sscanf_s(argv, "%lf,%lf", &x, &y);
		return Point::create(x, y);
	}
	if (type == Geometry::LINE)
	{
		double x0, y0,x1,y1;
		sscanf_s(argv, "%lf,%lf,%lf,%lf", &x0, &y0, &x1, &y1);
		return Line::create(x0, y0,x1,y1);
	}
	if (type == Geometry::RECT)
	{
		double x, y, width,height;
		sscanf_s(argv, "%lf,%lf,%lf,%lf", &x, &y, &width, &height);
		return Rect::create(x, y,width,height);
	}
	if (type == Geometry::CIRCLE)
	{
		double x, y,r;
		sscanf_s(argv, "%lf,%lf,%lf", &x, &y,&r);
		return Circle::create(x, y, r);
	}
	return nullptr;
}