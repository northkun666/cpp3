#ifndef __G_POINT_H__
#define __G_POINT_H__

#include "GGeometry.h"

namespace gcore{

	class gcore_geom_api GPoint:public GGeometry
	{
	protected:	
		GPoint(f64 x,f64 y);
	public:
		~GPoint(void);

		//!X
		f64 GetX();

		//!Y
		f64 GetY();

		//!
		void GetCoordinate(GCoordinate* pCoordinate);

		//!
		void SetCoordinate(f64 x,f64 y);

		//!
		void SetCoordinate(const GCoordinate& coordinate);

		//!
		virtual	GBox2dd GetBoundingBox();

		//!Clone
		virtual GGeometry* Clone();

		//!
		virtual GGeometry::EnumGeometryType GetGeometryType();

		//!Save
		virtual void Save(IWriteFile* pStream);

		//!Load
		virtual void Load(IReadFile* pStream);
		
		//!
		virtual void Move(const GCoordinate& offsetXY)
		{
			X+=offsetXY.X;
			Y+=offsetXY.Y;
		}
		
		//!
		virtual void Transform(ITransform* pTransformer);

	public:
		static GPoint* Create(f64 x=0,f64 y=0);

		static GPoint* Create(const GCoordinate& coordinate);

	protected:
		f64 X;
		f64 Y;
	};

}

#endif