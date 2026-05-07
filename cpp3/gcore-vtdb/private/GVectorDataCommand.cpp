#include "GVectorDataCommand.h"
#include "GVectorDataLayer.h"
namespace gcore{
		
	GVectorDataQuery::GVectorDataQuery(bool geometryField)
	{
		QueryGeometryField = geometryField;
		SpatialFilter = NULL;
		SpatialFilterType = GVectorDataQuery::SFT_NULL;
	}

	GVectorDataQuery::~GVectorDataQuery()
	{
		if(SpatialFilter)
		{
			SpatialFilter->Release();
		}
	}

	//!
	void GVectorDataQuery::AddField(const std::string& name)
	{
		QueryFieldList.push_back(name);
		Dirty = true;
	}

	//!
	u32 GVectorDataQuery::GetFieldCount()
	{
		return QueryFieldList.size();
	}

	void GVectorDataQuery::SetSqlWhere(const std::string& sql)
	{
		SqlWhere = sql;
		
		Dirty = true;
	}

	void GVectorDataQuery::SetSpatialFilter(EnumSpatialFilterType filterType,GGeometry* filter)
	{
		SpatialFilterType = filterType;
				
		if(SpatialFilter)
		{
			SpatialFilter->Release();
			SpatialFilter = NULL;
		}
		SpatialFilter = filter;
		SpatialFilter->AddRef();
		Dirty = true;
	}
}
