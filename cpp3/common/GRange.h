#ifndef __G_RANGE_H__
#define __G_RANGE_H__
#include "GTypes.h"
namespace gcore{
	template<class T>
	struct GRangeT
	{
		T a;
		T b;
		bool operator <(const GRangeT<T>& other)const
		{
			return a<other.a;
		}

		bool in(const T& value)
		{
			return value>=a&&value<=b;
		}

		bool intersect(const GRangeT<T>& other)
		{
			return other.a<=b&&other.b>=a;
		}
	};

	using GRange = GRangeT<int>;

}

#endif