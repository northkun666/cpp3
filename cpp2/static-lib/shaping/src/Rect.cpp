#include "shaping.h"
namespace shaping {
	Rect::Rect(double x, double y, double w, double h)
		:_x(x),_y(y),_width(w),_height(h)
	{

	}

	double Rect::x()
	{
		return _x;
	}
	
	double Rect::y()
	{
		return _y;
	}
	
	double Rect::width()
	{
		return _width;
	}

	double Rect::height()
	{
		return _height;
	}
	
	void Rect::setX(double x)
	{
		_x = x;
	}

	void Rect::setY(double y)
	{
		_y = y;
	}

	void Rect::setWidth(double width)
	{
		_width = width;
	}
	
	void Rect::setHeight(double height)
	{
		_height = height;
	}

	Geometry::eType	Rect::type()
	{
		return Geometry::RECT;
	}

	double	Rect::length()
	{
		return _width * 2+_height*2;
	}

	double	Rect::area()
	{
		return _width * _height;
	}

	std::string		Rect::toString()
	{
		char buf[1024];
		sprintf_s(buf, "RECT(%f,%f,%f,%f)", _x, _y, _width, _height);
		return std::string(buf);
	}
}