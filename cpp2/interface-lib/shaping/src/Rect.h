#pragma once
#include "shaping.h"
namespace shaping {
	class CRect :public Rect
	{
	public:
		CRect(double x, double y, double w, double h)
			:_x(x), _y(y), _width(w), _height(h)
		{
	
		}
		double x()
		{
			return _x;
		}

		double y()
		{
			return _y;
		}

		double width()
		{
			return _width;
		}

		double height()
		{
			return _height;
		}

		void setX(double x)
		{
			_x = x;
		}

		void setY(double y)
		{
			_y = y;
		}

		void setWidth(double width)
		{
			_width = width;
		}

		void setHeight(double height)
		{
			_height = height;
		}

		Geometry::eType	type()
		{
			return Geometry::RECT;
		}

		double	length()
		{
			return _width * 2 + _height * 2;
		}

		double	area()
		{
			return _width * _height;
		}

		std::string		toString()
		{
			char buf[1024];
			sprintf_s(buf, "RECT(%f,%f,%f,%f)", _x, _y, _width, _height);
			return std::string(buf);
		}
	private:
		double _x;
		double _y;
		double _width;
		double _height;
	};


	SHAPING_API
	Rect* Rect::create(double x0, double y0, double x1, double y1)
	{
		return new CRect(x0, y0, x1, y1);
	}
}