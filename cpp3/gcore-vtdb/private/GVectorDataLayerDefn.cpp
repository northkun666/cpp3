#include "GVectorDataLayerDefn.h"
namespace gcore{

	GVectorDataLayerDefn::GVectorDataLayerDefn(GVectorDataLayer::EnumVectorLayerType layerType)
	{
		LayerType = layerType;
	}

	GVectorDataLayerDefn::~GVectorDataLayerDefn(void)
	{
		int count = FieldDefList.size();
		for(int i=0;i<count;i++)
		{
			FieldDefList[i]->Release();
		}
		FieldDefList.clear();
	}

	//!图层类型
	GVectorDataLayer::EnumVectorLayerType GVectorDataLayerDefn::GetLayerType()
	{
		return LayerType;
	}


	//!得到字段的个数
	u32 GVectorDataLayerDefn::GetFieldCount()
	{
		return FieldDefList.size();
	}

	//!得到字段的定义
	GFieldDefn* GVectorDataLayerDefn::GetFieldDef(u32 index)
	{
		return FieldDefList[index];
	}

	//!添加字段
	void GVectorDataLayerDefn::AddField(const std::string& name,GFieldDefn::EnumFieldType fieldType,u32 size)
	{
		GFieldDefn* pDef = new GFieldDefn(name,fieldType,size);
		FieldDefList.push_back(pDef);
	}

	
	GVectorDataLayerDefn* GVectorDataLayerDefn::Create(GVectorDataLayer::EnumVectorLayerType layerType)
	{
		return new GVectorDataLayerDefn(layerType);
	}

}