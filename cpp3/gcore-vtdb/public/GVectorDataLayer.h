#ifndef __G_VECTOR_DATA_LAYER_H__
#define __G_VECTOR_DATA_LAYER_H__


#include "GVectorDataExports.h"
#include "GUnknown.h"
#include "GBox2d.h"
#include <string>
#include <vector>
namespace gcore{

	class GVectorDataSource;
	class GFieldDefn;
	class GVectorDataCommand;
	class GVectorDataQuery;
	class GVectorDataUpdate;
	class GVectorDataInsert;
	class IProgressUI;

	//!矢量数据图层
	class gcore_vtdb_api GVectorDataLayer:public GUnknown
	{
	public:
		//!矢量数据图层的类型
		enum EnumVectorLayerType
		{
			VLT_UNKNOWN,
			VLT_POINT,
			VLT_LINE_STRING,
			VLT_POLYGON,
			VLT_GEOMETRY_COLLECTION=0x10
		};

		//!空间索引的类型
		enum EnumSpatialIndexType
		{
			SIT_NONE,
			SIT_RTREE,
			SIT_GRID,
			SIT_TILED
		};
	public:
		GVectorDataLayer(const std::string& name);

		~GVectorDataLayer(void);

		virtual GVectorDataSource* GetDataSource()=0;

		//!得到名字
		virtual const std::string& GetName();

		//!图层类型
		virtual EnumVectorLayerType GetLayerType()=0;

		//!得到字段的个数
		virtual u32 GetFieldCount();

		//!得到字段的定义
		virtual GFieldDefn* GetFieldDef(u32 index);

		//!得到字段定义
		virtual GFieldDefn*  GetFieldDef(const std::string& name);

		//!得到包围盒
		virtual const GBox2dd& GetBoundingBox()=0;

		//!删除
		virtual bool DeleteFeature(u32 id){return false;}

		//!构建索引
		virtual void UpdateSpatialIndex(IProgressUI* pUI=NULL){}

		//!是否有空间索引
		EnumSpatialIndexType GetSpatialIndexType(){return SIT_NONE;}
		
		//!创建新的数据查询
		virtual GVectorDataQuery*  CreateQueryCommand(bool bGeometry){return NULL;}

		//!创建数据制图查询
		virtual GVectorDataQuery*  CreateMapDrawingQueryCommand(){return NULL;}

		//!得到数据插入
		virtual GVectorDataInsert* CreateInsertCommand(){return NULL;}

		//!
		virtual void setCRSDefn(const std::string& crs)=0;

		//
		virtual std::string getCRSDefn()=0;
		
	protected:
		std::string Name;
		std::vector<GFieldDefn*>	FieldDefList;
		EnumVectorLayerType LayerType;
	};

}

#endif