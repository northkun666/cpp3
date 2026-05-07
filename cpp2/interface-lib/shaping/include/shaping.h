//#pragma once
#ifndef __SHAPING_H__
#define __SHAPING_H__
#include <string>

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

	class Geometry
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
		virtual					~Geometry() {};
		virtual eType			type()=0;
		virtual double			length()=0;
		virtual double			area()=0;
		virtual std::string			toString() = 0;
	};

	class Point:public Geometry
	{
	public:
		virtual double x()=0;
		virtual double y()=0;
		virtual void   set(double x, double y)=0;
	public:
		SHAPING_API
		static Point* create(double x, double y);
	};

	class Line :public Geometry
	{
	public:
		virtual const point& p0()=0;
		virtual const point& p1()=0;
		virtual void set(double x0, double y0, double x1, double y1)=0;
	public:
		SHAPING_API
		static Line* create(double x0, double y0,double x1,double y1);
	};

	class Rect :public Geometry
	{
	public:
		virtual double x()=0;
		virtual double y()=0;
		virtual double width()=0;
		virtual double height()=0;
		virtual void setX(double x)=0;
		virtual void setY(double y)=0;
		virtual void setWidth(double width)=0;
		virtual void setHeight(double height)=0;
	public:
		SHAPING_API
		static Rect* create(double x0, double y0, double x1, double y1);
	};

	class Circle :public Geometry
	{
	public:
		virtual double x()=0;
		virtual double y()=0;
		virtual double r()=0;
		virtual void   set(double x, double y, double r)=0;
	public:
		SHAPING_API
		static Circle* create(double x, double y, double r);
	};
}

extern "C"
{
	SHAPING_API
	shaping::Geometry* createGeometry(shaping::Geometry::eType, const char* argv);
}
#endif