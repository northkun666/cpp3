//#pragma once
#ifndef __SHAPING_H__
#define __SHAPING_H__


#ifdef SHAPING_EXPORTS					  //导入/导出控制宏
#define SHAPING_API __declspec(dllexport) //导出修饰
#else
#define SHAPING_API __declspec(dllimport) //导入修饰
#endif


#include <string>
namespace shaping {
	const double PI = 3.1415926;
	struct point
	{
		point(double ax, double ay) :
			x(ax), y(ay)
		{
		}
		double x;
		double y;
	};

	class SHAPING_API Geometry
	{
	public:
		enum eType
		{
			Unknown,
			POINT,
			LINE,
			RECT,
			CIRCLE
		};
	public:
		virtual					~Geometry();
		virtual eType			type()=0;
		virtual double			length();
		virtual double			area();
		virtual std::string		toString()=0;
	};

	class SHAPING_API Point:public Geometry
	{
	public:
		Point(double x, double y);
		~Point();
		Geometry::eType type();
		double x();
		double y();
		void   set(double x, double y);
		virtual std::string		toString();
	private:
		double _x;
		double _y;
	};

	class SHAPING_API Line :public Geometry
	{
	public:
		Line(double x0, double y0, double x1, double y1);
		const point& p0();
		const point& p1();
		void set(double x0, double y0, double x1, double y1);
		virtual eType	type() ;
		virtual double	length();
		virtual std::string	toString();
	public:
		point _p0;
		point _p1;
	};

	class SHAPING_API Rect :public Geometry
	{
	public:
		Rect(double x, double y, double w, double h);
		double x();
		double y();
		double width();
		double height();
		void setX(double x);
		void setY(double y);
		void setWidth(double width);
		void setHeight(double height);

		virtual eType	type();
		virtual double	length();
		virtual double	area();
		virtual std::string	toString();
	private:
		double _x;
		double _y;
		double _width;
		double _height;
	};

	class SHAPING_API Circle :public Geometry
	{
	public:
		Circle(double x, double y, double r);
		double x();
		double y();
		double r();
		void   set(double x, double y, double r);

		virtual eType	type();
		virtual double	length();
		virtual double	area();
		virtual std::string	toString();
	private:
		double _x;
		double _y;
		double _r;
	};
}
#endif