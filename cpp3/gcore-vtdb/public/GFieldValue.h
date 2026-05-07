#ifndef __G_FIELD_VALUE_H__
#define __G_FIELD_VALUE_H__

#include "GVectorDataExports.h"
#include "GUnknown.h"
#include "GFieldDefn.h"
#include <time.h>
#include <variant>
namespace gcore
{

	using fvariant_t = std::variant<
		std::monostate,
		int,
		double,
		std::string,
		std::wstring>;
	//!字段值
	class gcore_vtdb_api GFieldValue:public GUnknown
	{
	public:
		GFieldValue()
		{
		
		}
		//!得到值
		fvariant_t GetValue();
		//!得到值的定义
		const fvariant_t& GetValueRef();
		//!设置值
		void SetValue(fvariant_t value)
		{
			Value = value;
		}
	protected:
		fvariant_t Value;
	};

}

#endif