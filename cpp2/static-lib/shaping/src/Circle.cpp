#include "shaping.h"// TODO: 这是一个库函数示例
#include <cmath>
namespace shaping {
	Circle::Circle(double x, double y, double r)
		:_x(x),_y(y),_r(r)
	{

	}
	
	double Circle::x()
	{
		return _x;
	}
	
	double Circle::y()
	{
		return _y;
	}
	
	double Circle::r()
	{
		return _r;
	}

	void   Circle::set(double x, double y, double r)
	{
		_x = x;
		_y = y;
		_r = r;
	}

	Geometry::eType	Circle::type()
	{
		return Geometry::CIRCLE;
	}

	double	Circle::length() 
	{
		return 2 * PI* _r;
	}

	double	Circle::area()
	{
		return   PI* _r*_r;
	}

	std::string		Circle::toString()
	{
		char buf[1024];
		sprintf_s(buf, "CIRCLE(%f,%f,%f)", _x, _y, _r);
		return std::string(buf);
	}
}