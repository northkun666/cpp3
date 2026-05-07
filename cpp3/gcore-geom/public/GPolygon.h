#ifndef __G_POLYGON_H__
#define __G_POLYGON_H__
#include "GLinearRing.h"

namespace gcore{

	class gcore_geom_api GPolygon:public GGeometry
	{
	protected:
		GPolygon();

		GPolygon(GLinearRing* externalRing);

		GPolygon(GLinearRing* externalRing,const vector<GLinearRing*>& internalRings);
	
	public:		
		~GPolygon(void);

		 //! 
		 GLinearRing* GetExternalRing();

		 //! 
		 u32		  GetInternalRingCount();

		 //! 
		 GLinearRing* GetInternalRingAt(u32 index);

		 //! 
		 void AddInternalRing(GLinearRing* ring,bool newCopy);

		 //! 
		 void RemoveInternalRing(u32 index);

		 //! 
		 void ClearAllInternalRings();

		 //! 
		 virtual GBox2dd GetBoundingBox();

		 //!Clone
		 virtual GGeometry* Clone();

		 //! 
		 virtual GGeometry::EnumGeometryType GetGeometryType();
		 
		 //!Save
		 virtual void Save(IWriteFile* pStream);

		 //!Load
		 virtual void Load(IReadFile* pStream);

		void  Transform(ITransform* pTransformer);

	public:
		static GPolygon* Create();

		static GPolygon* Create(GLinearRing* externalRing);

		static GPolygon* Create(GLinearRing* externalRing,const vector<GLinearRing*>& internalRing);

		static GPolygon* Create(u32 count,GCoordinate* pCoordinates);

		static GPolygon* Create(const vector<GCoordinate>& pCoordinates);

		static GPolygon* Create(f64 x0,f64 y0,f64 x1,f64 y1,f64 x2,f64 y2);

		static GPolygon* Create(const GCoordinate& p0,const GCoordinate& p1,const GCoordinate& p2);

		static GPolygon* Create(const GBox2dd& rect);
	
	public:
		GLinearRing*		ExternalRing;
		vector<GLinearRing*> InternalRings;
	};

}

#endif