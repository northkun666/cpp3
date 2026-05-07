#ifndef __G_RECTANGLE2D_H__
#define __G_RECTANGLE2D_H__

#include "GTypes.h"
#include "GVector2d.h"

namespace gcore
{
	template<class T>
	struct GBox2d
	{
	public:
		typedef GVector2d<T>	pointType;
		typedef GBox2d<T> selfType;
	public:
		GBox2d()
		{
			MaxEdge = pointType(-1e20,-1e20);
			MinEdge = pointType( 1e20, 1e20);		
		}

		GBox2d(T x1,T y1,T x2,T y2)
		{
			MinEdge = pointType(x1,y1);
			MaxEdge = pointType(x2,y2);
		}

		GBox2d(const pointType& minEdge,const pointType& maxEdge)
		{
			MinEdge = minEdge;
			MaxEdge = maxEdge;
		}

		GBox2d(const selfType& other)
		{
			MinEdge = other.MinEdge;
			MaxEdge = other.MaxEdge;
		}

		void Reset(T x1,T y1,T x2,T y2)
		{
			MinEdge = pointType(x1,y1);
			MaxEdge = pointType(x2,y2);
		}

		void Reset(const pointType& minEdge,const pointType& maxEdge)
		{
			MinEdge = minEdge;
			MaxEdge = maxEdge;
		}

		void Reset(const selfType& other)
		{
			MinEdge = other.MinEdge;
			MaxEdge = other.MaxEdge;
		}

		T GetWidth()const
		{
			return MaxEdge.X - MinEdge.X;
		}

		T GetHeight() const
		{
			return MaxEdge.Y - MinEdge.Y;
		}

		void AddPoint(T x,T y)
		{
			if(MinEdge.X>x)MinEdge.X = x;
			if(MinEdge.Y>y)MinEdge.Y = y;
			if(MaxEdge.X<x)MaxEdge.X = x;
			if(MaxEdge.Y<y)MaxEdge.Y = y;
		}

		void AddPoint(const pointType& position)
		{
			AddPoint(position.X,position.Y);
		}

		void AddRectangle(const selfType& other)
		{
			AddPoint(other.MinEdge);
			AddPoint(other.MaxEdge);
		}

		void Repair()
		{
			if(MinEdge.X>MaxEdge.X)
			{
				T t = MaxEdge.X;
				MaxEdge.X = MinEdge.X;
				MinEdge.X = t;
			}
			if(MinEdge.Y>MaxEdge.Y)
			{
				T t = MaxEdge.Y;
				MaxEdge.Y = MinEdge.Y;
				MinEdge.Y = t;
			}
		}

		bool IsPointIn(const pointType& point)
		{
			return  
				(point.X <= MaxEdge.X && point.X >= MinEdge.X)
				&&
				(point.Y <= MaxEdge.Y && point.Y >= MinEdge.Y);
		}

		bool IsRectCollided(const GBox2d<T>& other) const
		{
			return (MaxEdge.Y > other.MinEdge.Y &&
				MinEdge.Y < other.MaxEdge.Y &&
				MaxEdge.X > other.MinEdge.X &&
				MinEdge.X < other.MaxEdge.X);
		}

	public:
		GVector2d<T> MinEdge;
		GVector2d<T> MaxEdge;
	};

	typedef GBox2d<f32> GBox2df;
	typedef GBox2d<f64> GBox2dd;


}

#endif