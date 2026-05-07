#ifndef __G_VECTOR_DATA_SOURCE_SQLite_API_H__
#define __G_VECTOR_DATA_SOURCE_SQLite_API_H__
#include "DllExportUtils.h"
#include "GVectorDataSource.h"
#include "GVectorDataLayer.h"
#include "GVectorDataLayerDefn.h"
#include "GVectorDataCommand.h"

#ifdef GCORE_VTDB_SQLITE_EXPORTS
	#define gcore_vtdb_sqlite_api  gcore_dll_export
#else
	#define gcore_vtdb_sqlite_api  gcore_dll_import
#endif

namespace gcore {
	
	GVectorDataSource* 	gcore_vtdb_sqlite_api	 CreateVectorDataSourceSQLite( const char* file,const char* name="");
	
	GVectorDataSource*	gcore_vtdb_sqlite_api	 OpenVectorDataSourceSQLite( const char* file,const char* name="");
}

#endif
