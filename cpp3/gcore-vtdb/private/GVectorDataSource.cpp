#include "GVectorDataSource.h"
namespace gcore{

	GVectorDataSource::GVectorDataSource(const std::string& name)
	{
		Name = name;
	}

	GVectorDataSource::~GVectorDataSource(void)
	{
		
	}

	const std::string& GVectorDataSource::GetName()
	{
		return Name;
	}
	GVectorDataSource::EnumVectorDSStatus	GVectorDataSource::GetStatus()
	{
		return Status;
	}
}
