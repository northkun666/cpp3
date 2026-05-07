#include "shaping.h"
#include <cmath>

// TODO: 这是一个库函数示例
namespace shaping {

	Line::Line(double x0, double y0, double x1, double y1)
		:_p0(x0, y0), _p1(x1, y1)
	{

	}
	const point& Line::p0()
	{
		return _p0;
	}
	const point& Line::p1()
	{
		return _p1;
	}

	void Line::set(double x0, double y0, double x1, double y1)
	{
		_p0 = point(x0, y0);
		_p1 = point(x1, y1);
	}

	Geometry::eType	Line::type()
	{
		return Geometry::LINE;
	}
	
	double	Line::length()
	{
		return sqrt((_p0.y - _p1.y)*(_p0.x - _p1.x) + (_p0.y - _p1.y)*(_p0.y - _p1.y));
	}

	std::string		Line::toString()
	{
		char buf[1024];
		sprintf_s(buf, "LINE(%f,%f,%f,%f)", _p0.x,_p0.y,_p1.x,_p1.y);
		return std::string(buf);
	}
}
