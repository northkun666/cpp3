#ifndef __G_MULTI_GEOMETRY_H__
#define __G_MULTI_GEOMETRY_H__

#include "GGeometry.h"
namespace gcore{

	class gcore_geom_api GMultiGeometry:public GGeometry
	{
	protected:
		GMultiGeometry(GGeometry::EnumGeometryType primitiveType);
	public:
		~GMultiGeometry(void);

		u32 GetGeometryCount();

		GGeometry* GetGeometryAt(u32 index);
	
		virtual	GBox2dd GetBoundingBox();

		virtual GGeometry* Clone();

		virtual GGeometry::EnumGeometryType GetGeometryType();

		void AppendGeometry(GGeometry* pGeometry,bool newCopy);

		void RemoveGeometry(u32 index);

		void Clear();
		
		//!Save
		virtual void Save(IWriteFile* pStream);

		//!Load
		virtual void Load(IReadFile* pStream);


		void  Transform(ITransform* pTransformer);

	public:
		static GMultiGeometry* Create(const vector<GGeometry*>& geometries,GGeometry::EnumGeometryType	primitiveType=GGeometry::GT_UNKNOWN);

		static GMultiGeometry* Create(GGeometry* pGeometry,GGeometry::EnumGeometryType	primitiveType=GGeometry::GT_UNKNOWN);

		static GMultiGeometry* Create(GGeometry::EnumGeometryType	primitiveType=GGeometry::GT_UNKNOWN);
	protected:
		vector<GGeometry*> Geometries;
		GGeometry::EnumGeometryType PrimitiveType;
	};

}
#endif
