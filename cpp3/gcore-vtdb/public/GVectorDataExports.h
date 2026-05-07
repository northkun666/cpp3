#ifndef __G_VECTOR_DATA_EXPORTS_H__
#define __G_VECTOR_DATA_EXPORTS_H__
#include "DllExportUtils.h"
#ifndef GCORE_VTDB_EXPORTS
    #define gcore_vtdb_api gcore_dll_export
#else
    #define gcore_vtdb_api gcore_dll_import
#endif

#endif
