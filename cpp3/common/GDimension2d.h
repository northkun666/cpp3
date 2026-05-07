#ifndef __GP_DIMENSION2D_H_INCLUDED__
#define __GP_DIMENSION2D_H_INCLUDED__

#include "GTypes.h"

namespace gcore
{
	//! Specifies a 2 dimensional size.
	template <class T>
	class GDimension2d
	{
		public:
			GDimension2d()
				: Width(0), Height(0) {};

			GDimension2d(const T& width, const T& height)
				: Width(width), Height(height) {};

			bool operator == (const GDimension2d<T>& other) const
			{
				return Width == other.Width && Height == other.Height;
			}

			bool operator != (const GDimension2d<T>& other) const
			{
				return ! (*this == other);
			}

			GDimension2d<T>& set(const T& width, const T& height) 
			{
				Width = width;
				Height = height;
				return *this;
			}

			GDimension2d<T> operator/(const T& scale) 
			{
				return GDimension2d<T>(Width/scale, Height/scale);
			}

			GDimension2d<T> operator*(const T& scale) 
			{
				return GDimension2d<T>(Width*scale, Height*scale);
			}

			T Width, Height;
	};

	//! Typedef for a f32 dimension.
	typedef GDimension2d<f32> GDimension2df;
	//! Typedef for an integer dimension.
	typedef GDimension2d<s32> GDimension2di;

	template<class T>
	using dimension2d = GDimension2d<T>;
}

#endif

