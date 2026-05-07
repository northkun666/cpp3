#include "GVectorDataLayer.h"
#include "GFieldDefn.h"

namespace gcore{

	GVectorDataLayer::GVectorDataLayer(const std::string& name)
	{
		Name  = name;
	}

	GVectorDataLayer::~GVectorDataLayer(void)
	{
		u32 count =FieldDefList.size();
		for(int i=0;i<count;i++)
		{
			FieldDefList.at(i)->Release();
		}
	}


	//! 
	const std::string& GVectorDataLayer::GetName()
	{
		return Name;
	}


	//! 
	u32 GVectorDataLayer::GetFieldCount()
	{
		return FieldDefList.size();
	}

	//! 
	GFieldDefn* GVectorDataLayer::GetFieldDef(u32 index)
	{
		return FieldDefList[index];
	}
	
	//!µÃµ½×Ö¶Î¶¨Òå
	GFieldDefn*  GVectorDataLayer::GetFieldDef(const std::string& name)
	{
		u32 count = FieldDefList.size();
		for(int i=0;i<count;i++)
		{
			if(name == FieldDefList.at(i)->GetName())
			{
				return FieldDefList.at(i);
			}
		}
		return NULL;
	}
}