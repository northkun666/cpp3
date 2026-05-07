#ifndef __G_FIELD_DEF_H__
#define __G_FIELD_DEF_H__

#include "GVectorDataExports.h"
#include "GUnknown.h"
#include <string>
namespace gcore{

	class gcore_vtdb_api GFieldDefn:public GUnknown
	{
	public:
		//!
		enum EnumFieldType
		{
			ftUnknown,
			ftInteger,
			ftReal,
			ftText,
			ftDateTime,
			ftTextW,
			ftBinary,
			ftGeometry
		};
	protected:
		//!
		GFieldDefn(const std::string& name,EnumFieldType fldType,u32 fieldSize);
	public:
		~GFieldDefn(void);
		//字段名称
		const std::string& GetName();
		//!字段类型
		EnumFieldType  GetFieldType();
		//!字段大小
		u32			   GetFieldSize();
	private:
		std::string	     Name;
		EnumFieldType	 FieldType;
		u32				 FieldSize;

		friend class GVectorDataLayerDefn;
		friend class GVectorDataLayer;
		friend class GVectorDataQueryResultSQLite;
	};

}

#endif