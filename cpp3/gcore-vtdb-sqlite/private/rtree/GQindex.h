#ifndef __G_GEOMETRY_RASTERIZER_H__
#define __G_GEOMETRY_RASTERIZER_H__

#include "GCoreBase.h"
#include "GGeometry.h"
#include "GLineString.h"
#include "GPolygon.h"
#include "GMultiGeometry.h"
#include "agg2d.h"


using Graphics = Agg2D;
using Bitmap   = Agg2D::Image;
using Color =    Agg2D::Color;


namespace gcore
{
	using Point = GVector2df;
	//!
	struct GQINDEX
	{
		u32 LEVEL:8;
		u32 X:24;
		u32 Y:24;
		union{
			unsigned long long IMAGE;
			struct
			{
				u8	scan0;
				u8  scan1;
				u8  scan2;
				u8	scan3;				
				u8	scan4;
				u8  scan5;
				u8  scan6;
				u8	scan7;
			};
		};
	};

	typedef GQINDEX	QCODE;

	class QCodeOp
	{
	public:
		QCodeOp();

		static QCODE Align(QCODE q1,QCODE q2);

		//!判断包围盒求交
		static bool IntersectBox( QCODE q1, QCODE q2);

		//!判断QCODE相交
		static bool IntersectBitmap( QCODE q1, QCODE q2);

		//!判断QCODE求交
		static bool Intersect(const QCODE q1,const QCODE q2);

		static QCODE DownL(const QCODE& q,int level);
		
		//!降为下一级
		static QCODE DownL1(const QCODE& q);

		//!降为下两级
		static QCODE DownL2(const QCODE& q);

		//!将为下三级
		static QCODE DownL3(const QCODE& q,int level=3);

	public:
		static u8 LEVEL_1_0[256];
		static u8 LEVEL_1_1[256];

		static u8 LEVEL_2_0[256];
		static u8 LEVEL_2_1[256];
		static u8 LEVEL_2_2[256];
		static u8 LEVEL_2_3[256];

		
		static u8 LEVEL_3_0[256];
		static u8 LEVEL_3_1[256];
		static u8 LEVEL_3_2[256];
		static u8 LEVEL_3_3[256];
		static u8 LEVEL_3_4[256];
		static u8 LEVEL_3_5[256];
		static u8 LEVEL_3_6[256];
		static u8 LEVEL_3_7[256];

		static void buildDownLevelTable();

	};
	//!光栅化
	class GQIndexRasterizer
	{
	public:
		//!构造函数
		GQIndexRasterizer(void);

		//!析构函数
		~GQIndexRasterizer(void);

		//!初始化
		void Initialize(const GBox2dd& bbox);

		//!反初始化
		void Uninitialize();

		//!获取调整后的包围盒
		const GBox2dd GetAdjustedBoundingBox();

		//!获取级别像素大小
		f64	   GetLevelPixelSize(u32 level);

		//!获取级别维度
		u32    GetLevelDimension(u32 level);

		//!光栅化几何对象
		GQINDEX  RasterizeGeometry(GGeometry* pGeometry);

		//!static
		static bool GetIndexPixelFlag(GQINDEX* pQIndex,u8 x,u8 y);

		//!设置索引像素标志
		static void SetIndexPixelFlag(GQINDEX* pQIndex,u8 x,u8 y,bool flag);
	private:
		inline void RasterizeGeometry(Graphics& graphics,const GVector2dd& minEdge,GLineString* lineString,f64 d);

		inline void RasterizeGeometry(Graphics& graphics,const GVector2dd& minEdge,GPolygon* polygon,f64 d);
	private:
	    Graphics					CachedGraphics;
		Bitmap						CachedBitmap;
		u8*							CachedBitmapData;		
		GBox2dd						AdjustedBBox;
		GVector2dd					BBoxMinEdge;
		GVector2dd					BBoxDimension;

	};
	// class gcoreDrawing;
	// void DrawQCode(GQIndexRasterizer* ras,gcoreDrawing* pDrawing,QCODE& qindex,Color color= Color(100,0,0,0));
}

#endif