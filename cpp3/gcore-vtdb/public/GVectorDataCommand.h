#ifndef __G_VECTOR_DATA_COMMAND_H__
#define __G_VECTOR_DATA_COMMAND_H__

#include "GVectorDataExports.h"
#include "GFieldDefn.h"
#include "GGeometry.h"
#include "GFieldValue.h"
namespace gcore{

	class GVectorDataLayer;

	class gcore_vtdb_api GVectorDataQueryResult:public GUnknown
	{
	public:
		//!是否已经结束
		virtual bool IsEOF()=0;
		//!重置
		virtual void Reset() = 0;
		//!移动
		virtual bool MoveNext()=0;

		//!得到Id
		virtual u32			GetId()=0;

		//!得到几何
		virtual GGeometry*	GetGeometry()=0;

		//!得到字段值
		virtual const fvariant_t&		GetFieldValue(u32 index)=0;

		//!得到字段的值
		virtual const fvariant_t&		GetFieldValue(const std::string& fieldName)=0;

		//!得到字段个数
		virtual  u32		GetFieldCount()=0;

		//!得到字段定义
		virtual  GFieldDefn* GetFieldDef(u32 index)=0;
	};

	class gcoreDrawing;

	class gcore_vtdb_api GVectorDataQuery:public GUnknown
	{
	public:
		enum EnumSpatialFilterType
		{
			SFT_NULL,
			SFT_BOUNDING_BOX,
			SFT_QCODE
		};
	public:
		GVectorDataQuery(bool geometryField);

		~GVectorDataQuery();
		
		//!添加字段
		void AddField(const std::string& name);

		//!得到字段个数
		u32 GetFieldCount();

		//!设置SQL
		void SetSqlWhere(const std::string& sql);

		//!设置包围盒
		void SetSpatialFilter(EnumSpatialFilterType filterType,GGeometry* filter);

		virtual GVectorDataQueryResult* Execute()=0;

		virtual void DrawDebug(gcoreDrawing* pDrawing,EnumSpatialFilterType filterType,GGeometry* filter){}

	protected:
		//!
		virtual GVectorDataLayer* GetDataLayer()=0;
	protected:
		bool				   Dirty;
		std::string			   SqlWhere;
		GBox2dd		   		   BoundingBoxFilter;
		
		EnumSpatialFilterType SpatialFilterType;
		GGeometry*			  SpatialFilter;
		bool				  QueryGeometryField;
		vector<std::string>   QueryFieldList;
	};

	//!插入命令
	class gcore_vtdb_api GVectorDataInsert:public GUnknown
	{
	public:		
		GVectorDataInsert(){}

		virtual ~GVectorDataInsert(){}

		//!设置几何字段
		virtual void SetGeometry(GGeometry* pGeometry)=0;

		//!设置字段的值
		virtual void SetFieldValue(u32 index,const fvariant_t& val)=0;

		//!设置字段的值
		virtual void SetFieldValue(const std::string& fieldName,const fvariant_t& val)=0;

		//!执行
		virtual void Execute()=0;
	protected:

	};
}

#endif