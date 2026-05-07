#ifndef __G_POSITION_H_INCLUDED__
#define __G_POSITION_H_INCLUDED__

#include "GTypes.h"
#include "GDimension2d.h"

namespace gcore
{
		//! Simple class for holding 2d coordinates.
		/** Not supposed for doing geometric calculations.
		use vector2d instead for things like that. 
		*/
		template <class T>
		class GPosition2d
		{
		public:
			GPosition2d(T x, T y)
				: X(x), Y(y) {};


			GPosition2d()
				: X(0), Y(0) {};


			GPosition2d(const GPosition2d<T>& other)
				: X(other.X), Y(other.Y) {};


			bool operator == (const GPosition2d<T>& other) const
			{
				return X == other.X && Y == other.Y;
			}


			bool operator != (const GPosition2d<T>& other) const
			{
				return X != other.X || Y != other.Y;
			}

			const GPosition2d<T>& operator+=(const GPosition2d<T>& other)
			{
				X += other.X;
				Y += other.Y;
				return *this;
			}

			const GPosition2d<T>& operator-=(const GPosition2d<T>& other)
			{
				X -= other.X;
				Y -= other.Y;
				return *this;
			}

			const GPosition2d<T>& operator+=(const dimension2d<T>& other)
			{
				X += other.Width;
				Y += other.Height;
				return *this;
			}

			const GPosition2d<T>& operator-=(const dimension2d<T>& other)
			{
				X -= other.Width;
				Y -= other.Height;
				return *this;
			}

			GPosition2d<T> operator-(const GPosition2d<T>& other) const
			{
				return GPosition2d<T>(X-other.X, Y-other.Y);
			}

			GPosition2d<T> operator+(const GPosition2d<T>& other) const
			{
				return GPosition2d<T>(X+other.X, Y+other.Y);
			}

			GPosition2d<T> operator*(const GPosition2d<T>& other) const
			{
				return GPosition2d<T>(X*other.X, Y*other.Y);
			}

			GPosition2d<T> operator*(const T& scalar) const
			{
				return GPosition2d<T>(X*scalar, Y*scalar);
			}

			GPosition2d<T> operator+(const dimension2d<T>& other) const
			{
				return GPosition2d<T>(X+other.Width, Y+other.Height);
			}

			GPosition2d<T> operator-(const dimension2d<T>& other) const
			{
				return GPosition2d<T>(X-other.Width, Y-other.Height);
			}

			const GPosition2d<T>& operator=(const GPosition2d<T>& other) 
			{
				X = other.X;
				Y = other.Y;
				return *this;
			}

			T X, Y;
		};

		//! Typedef for a f32 position.
		typedef GPosition2d<f32> position2df;
		//! Typedef for an integer position.
		typedef GPosition2d<s32> position2di;

		template <class T>
		using position2d = GPosition2d<T>;
} // end namespace gp

#endif

