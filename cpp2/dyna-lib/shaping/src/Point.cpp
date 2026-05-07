#include "shaping.h"
namespace shaping {
	Point::Point(double x, double y)
		:_x(x),_y(y)
	{
	}

	Point::~Point()
	{
	}
	
	Geometry::eType Point::type()
	{
		return Geometry::POINT;
	}

	double Point::x()
	{
		return _x;
	}

	double Point::y()
	{
		return _y;
	}

	void   Point::set(double x, double y)
	{
		_x = x; 
		_y = y;
	}
	std::string		Point::toString()
	{
		char buf[1024];
		sprintf_s(buf, "POINT(%f,%f)", _x, _y);
		return std::string(buf);
	}
}