#include "GFieldDefn.h"
namespace gcore{

	//!
	GFieldDefn::GFieldDefn(const std::string& name,EnumFieldType fldType,u32 fieldSize)
		:Name(name),FieldType(fldType),FieldSize(fieldSize)
	{

	}

	GFieldDefn::~GFieldDefn(void)
	{
	}
 
	const std::string& GFieldDefn::GetName()
	{
		return Name;
	}
 
	GFieldDefn::EnumFieldType  GFieldDefn::GetFieldType()
	{
		return FieldType;
	}
 
	u32			   GFieldDefn::GetFieldSize()
	{
		return FieldSize;
	}
}
