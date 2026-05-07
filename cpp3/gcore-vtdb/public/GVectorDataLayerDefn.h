#ifndef __G_VECTOR_DATA_LAYER_DEF_H__
#define __G_VECTOR_DATA_LAYER_DEF_H__

#include "GVectorDataExports.h"
#include "GUnknown.h"
#include "GFieldDefn.h"
#include "GVectorDataLayer.h"
#include <vector>

namespace gcore{

	//!图层定义
	class gcore_vtdb_api GVectorDataLayerDefn:public GUnknown
	{
	public:
		~GVectorDataLayerDefn(void);

		//!图层类型
		GVectorDataLayer::EnumVectorLayerType GetLayerType();

		//!得到字段的个数
		u32 GetFieldCount();

		//!得到字段的定义
		GFieldDefn* GetFieldDef(u32 index);

		//!添加字段
		void AddField(const std::string& name,GFieldDefn::EnumFieldType fieldType,u32 size);

	public:
		static GVectorDataLayerDefn* Create(GVectorDataLayer::EnumVectorLayerType layerType);
	private:
		GVectorDataLayerDefn(GVectorDataLayer::EnumVectorLayerType layerType);

		std::vector<GFieldDefn*> FieldDefList;
		GVectorDataLayer::EnumVectorLayerType LayerType;

	};

}

#endif