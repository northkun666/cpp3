#pragma once
#include "shaping.h"// TODO: 这是一个库函数示例
#include <cmath>
namespace shaping {
	class CCircle :public Circle
	{
	public:
		CCircle(double x, double y, double r)
			:_x(x), _y(y), _r(r)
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

		double r()
		{
			return _r;
		}

		void   set(double x, double y, double r)
		{
			_x = x;
			_y = y;
			_r = r;
		}

		Geometry::eType	type()
		{
			return Geometry::CIRCLE;
		}

		double	length()
		{
			return 2 * PI* _r;
		}

		double	area()
		{
			return   PI * _r*_r;
		}

		std::string		toString()
		{
			char buf[1024];
			sprintf_s(buf, "CIRCLE(%f,%f,%f)", _x, _y, _r);
			return std::string(buf);
		}
	private:
		double _x;
		double _y;
		double _r;
	};

	SHAPING_API
	Circle* Circle::create(double x,double y,double r)
	{
		return new CCircle(x, y, r);
	}
}