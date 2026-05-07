#pragma once
#include "shaping.h"
#include <cmath>

// TODO: 这是一个库函数示例
namespace shaping {
	class CLine :public Line
	{
	public:
		CLine(double x0, double y0, double x1, double y1)
			:_p0(x0, y0), _p1(x1, y1)
		{

		}
		const point& p0()
		{
			return _p0;
		}
		const point& p1()
		{
			return _p1;
		}

		void set(double x0, double y0, double x1, double y1)
		{
			_p0 = point(x0, y0);
			_p1 = point(x1, y1);
		}

		Geometry::eType	type()
		{
			return Geometry::LINE;
		}

		double	length()
		{
			return sqrt((_p0.y - _p1.y)*(_p0.x - _p1.x) + (_p0.y - _p1.y)*(_p0.y - _p1.y));
		}

		double	area()
		{
			return 0;
		}

		std::string		toString()
		{
			char buf[1024];
			sprintf_s(buf, "LINE(%f,%f,%f,%f)", _p0.x, _p0.y, _p1.x, _p1.y);
			return std::string(buf);
		}


	private:
		point _p0;
		point _p1;
	};


	SHAPING_API
	Line* Line::create(double x0, double y0, double x1, double y1)
	{
		return new CLine(x0, y0, x1, y1);
	}
}
