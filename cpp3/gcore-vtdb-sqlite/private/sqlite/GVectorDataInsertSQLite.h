#ifndef __GVectorDataInsertSQLite_H__
#define __GVectorDataInsertSQLite_H__
#include "GCoreBase.h"
#include "GVectorDataCommand.h"
#include "sqliteInclude.h"
#include "GQindex.h"
#include "FileUtils.h"

namespace gcore{

	class GVectorDataLayerSQLite;

	class GVectorDataInsertSQLite:public GVectorDataInsert
	{
	public:
		GVectorDataInsertSQLite(GVectorDataLayerSQLite* pDataLayer);

		~GVectorDataInsertSQLite(void);
		//!设置几何字段
		virtual void SetGeometry(GGeometry* pGeometry);
		//!设置字段的值
		virtual void SetFieldValue(u32 index,const fvariant_t& val);
		//!设置字段的值
		virtual void SetFieldValue(const string& fieldName,const fvariant_t& val);
		//!执行
		virtual void Execute();
	private:
		GVectorDataLayerSQLite* Layer;
		sqlite3_stmt*		    Command;
		GGeometry*				Geometry;
		QCODE					QCode;
		string     				Sql;
		GMemoWriteFile*			MemFile;
		long					GeomField;

	};

}


#endif