#ifndef __G_VECTOR_DATA_SOURCE_SQLite_H__
#define __G_VECTOR_DATA_SOURCE_SQLite_H__

#include "GVectorDataSource.h"
#include "sqliteInclude.h"
#include "GQindex.h"

namespace gcore{

	class GVectorDataLayerSQLite;

	//!
	class  GVectorDataSourceSQLite:public GVectorDataSource
	{
	private:
		//!构造函数
		GVectorDataSourceSQLite(const string& name,sqlite3* dbConnection);
		//!
		void Open();
	public:
		~GVectorDataSourceSQLite(void);
		//!关闭
		virtual bool	Close();

		//!获取数据源类型
		virtual EnumVectorDSType GetDSType();

		//!获取矢量图层数量
		virtual u32	GetVectorLayerCount();

		//!获取矢量图层
		virtual GVectorDataLayer*	GetLayer(u32 index);

		//!获取矢量图层
		virtual GVectorDataLayer*	GetLayer(const string& name);

		//!创建矢量图层
		GVectorDataLayer*			CreateLayer(const string& name,GVectorDataLayerDefn* pLayerDefn);

		//!删除矢量图层
		bool						DeleteLayer(const string& name);

		string						GetValidLayerName(const string& baseName);
	private:
		sqlite3* GetDBConnection();

		void change_layer_crs(GVectorDataLayerSQLite* pLayer,const string& crs);

		friend	class GVectorDataLayerSQLite;
		friend	class GVectorDataInsertSQLite;
		friend  class GVectorDataQuerySQLite;
	public:
		static GVectorDataSourceSQLite* Create(const string& file,const string& name);
		static GVectorDataSourceSQLite* Open(const string& file,const string& name);

	protected:
		string							ConnectionString;
		sqlite3*						DbConnection;
		vector<GVectorDataLayerSQLite*>	Layers;
		GQIndexRasterizer*				QCodeRasterizer;
	};

}


#endif