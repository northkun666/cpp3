#include "GFieldValue.h"
namespace gcore{

    //!得到值
    fvariant_t GFieldValue::GetValue()
    {
        return Value;
    }
    //!得到值的定义
    const fvariant_t& GFieldValue::GetValueRef()
    {
        return Value;
    }
		//!设置值
}