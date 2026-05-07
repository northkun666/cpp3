#pragma once
#include "shaping.h"
namespace shaping {
	class CPoint :public Point
	{
	public:
		CPoint(double x, double y) :
			_x(x), _y(y)
		{

		}

		Geometry::eType type()
		{
			return Geometry::POINT;
		}

		double x()
		{
			return _x;
		}

		double y()
		{
			return _y;
		}

		void   set(double x, double y)
		{
			_x = x;
			_y = y;
		}
		
		std::string	 toString()
		{
			char buf[1024];
			sprintf_s(buf, "POINT(%f,%f)", _x, _y);
			return std::string(buf);
		}

		virtual double length() { return 0; }
		virtual double area() { return 0; }
	private:
		double _x;
		double _y;
	};

	SHAPING_API
		Point* Point::create(double x, double y)
	{
		return new CPoint(x,y);
	}
}