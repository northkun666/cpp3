#ifndef __G_GEOMETRY_H__
#define __G_GEOMETRY_H__
#include "IFile.h"
#include "GVector2d.h"
#include "GBox2d.h"
#include "GUnknown.h"
#include "DllExportUtils.h"

#ifndef __GCORE_GEOM_EXPORTS__
	#define gcore_geom_api gcore_dll_import
#else
	#define gcore_geom_api gcore_dll_export
#endif

namespace gcore{
	typedef GVector2dd  GCoordinate;
	class ITransform:public GUnknown
	{
	public:
		virtual void Transform(double inX,double inY,double* outX,double* outY)=0;
	};

	//!几何对象的基类
	class gcore_geom_api GGeometry:public GUnknown
	{
	public:
	 //!几何类型
	 enum EnumGeometryType 
	 {
		GT_UNKNOWN,
		GT_POINT,
		GT_LINE_STRING,
		GT_LINEAR_RING,
		GT_POLYGON,
		GT_COLLECTION=0x00000010,
		GT_MULTI_POINT=GT_COLLECTION|GT_POINT,
		GT_MULTI_LINE_STRING=GT_COLLECTION|GT_LINE_STRING,
		//GT_MULTI_LINEAR_RING=GT_COLLECTION|GT_LINEAR_RING,
		GT_MULTI_POLYGON=GT_COLLECTION|GT_POLYGON,
	 };
	public:
		//!构造函数
		GGeometry(void):GUnknown(){}
		
		//!析构函数
		virtual	~GGeometry(void){}

		//!得到包围盒
		virtual	GBox2dd GetBoundingBox()=0;

		//!Clone
		virtual GGeometry* Clone()=0;

		//!得到几何类型
		virtual GGeometry::EnumGeometryType GetGeometryType(){return GT_UNKNOWN;}

		//!Save
		virtual void Save(IWriteFile* pStream){}

		//!Load
		virtual void Load(IReadFile* pStream){}

		//!对几何对象进行坐标变换
		virtual void Transform(ITransform* pTransformer)=0;

		////!
		////返回几何对象的中心点，可以是所有点的平均值代替。
		//virtual GCoordinate GetCentriod() = 0;
		////!返回几何对象的长度，点是0
		//virtual double		GetLength() = 0;
		////!返回几何对象的面积
		//virtual double		GetArea() = 0;
	public:
		//!从流中创建
		static GGeometry* CreateFromStream(IReadFile* pStream);
		
		//!保存到流中
		static void SaveToStream(GGeometry* pGeometry,IWriteFile* pStream);

		static GGeometry* CreateFromWKT(const char* wkt);
	protected:
	};
}

#endif
