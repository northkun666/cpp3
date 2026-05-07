#include "GVectorDataSourceSQLite.h"
#include "GVectorDataLayerDefn.h"
#include "GVectorDataLayerSQLite.h"
#include "GSqlHelper.h"
#include "gcore-vtdb-sqlite.h"
#include <filesystem>

#include <algorithm>
#include <cctype>
#include <assert.h>
#include <string>

namespace gcore{

	GVectorDataSourceSQLite::GVectorDataSourceSQLite(const string& name,sqlite3* dbConnection)
		:GVectorDataSource(name)
	{
		DbConnection = dbConnection;
		QCodeRasterizer = new GQIndexRasterizer();
		QCodeRasterizer->Initialize(GBox2dd(60,0,140,80));
	}

	GVectorDataSourceSQLite::~GVectorDataSourceSQLite(void)
	{
		delete QCodeRasterizer;
	}

	//!关闭
	bool	GVectorDataSourceSQLite::Close()
	{	
		for(int i=0;i<Layers.size();i++)
		{
			Layers[i]->Release();
		}
		sqlite3_close(DbConnection);
		return true;
	}

	//!得到数据库类型
	GVectorDataSource::EnumVectorDSType GVectorDataSourceSQLite::GetDSType()
	{
		return GVectorDataSource::VDT_SQLite;
	}

	//!得到图层数
	u32	GVectorDataSourceSQLite::GetVectorLayerCount()
	{
		return Layers.size();
	}

	//!得到图层
	GVectorDataLayer* GVectorDataSourceSQLite::GetLayer(u32 index)
	{
		return Layers[index];
	}

	//!得到图层
	GVectorDataLayer* GVectorDataSourceSQLite::GetLayer(const string& name)
	{
		for(int i=0;i<Layers.size();i++)
		{
			if(Layers[i]->GetName()==name)
				return Layers[i];
		}
		return NULL;
	}


	void GVectorDataSourceSQLite::change_layer_crs(GVectorDataLayerSQLite* pLayer,const string& crs)
	{
		sqlite3_exec(DbConnection,"BEGIN TRANSACTION",NULL,NULL,NULL);
		string sql = string("Update GM_LAYER_REGISTER_TABLE Set GM_SRID=? Where GM_NAME=?");
		sqlite3_stmt* stmt = NULL;
		int hr = sqlite3_prepare_v2(DbConnection, sql.c_str(), -1, &stmt, NULL);
		assert(hr == SQLITE_OK);
		sqlite3_bind_text(stmt, 1, crs.c_str(), -1, SQLITE_STATIC);
		sqlite3_bind_text(stmt, 2, pLayer->GetName().c_str(), -1, SQLITE_STATIC);
		hr = sqlite3_step(stmt);
		assert(hr == SQLITE_DONE);
		sqlite3_finalize(stmt);
		sqlite3_exec(DbConnection, "COMMIT", NULL, NULL, NULL);	
	}

	//!创建图层
	GVectorDataLayer* GVectorDataSourceSQLite::CreateLayer(const string& name,GVectorDataLayerDefn* pLayerDefn)
	{
		string layerName =GetValidLayerName(name);
		
		string tableName =string("GM_")+layerName;


		string sql=
		    string("Create Table if not exists ")
			+tableName+string(" (")
			+string(" GM_ID integer primary key autoincrement,");

		sql+=string(" GM_MINX     float,");
		sql+=string(" GM_MINY     float,");
		sql+=string(" GM_MAXX     float,");
		sql+=string(" GM_MAXY     float,");
		sql+=string(" GM_IK       int,");
		sql+=string(" GM_QCODE    blob,");

		int count = pLayerDefn->GetFieldCount();
		for(int i=0;i<count;i++)
		{
			GFieldDefn* pDef = pLayerDefn->GetFieldDef(i);
			string field = GSqlHelper::GetSqlStatementOfField(pDef->GetName(),pDef->GetFieldType(),pDef->GetFieldSize());
			sql+=field+string(",");
		}
		sql+=string("GM_GEOMETRY blob");
		sql+=string(")");
		
		auto hr = sqlite3_exec(DbConnection,sql.c_str(),NULL,NULL,NULL);
	
		sql=string("Insert Into GM_LAYER_REGISTER_TABLE(GM_NAME,GM_TABLE_NAME,GM_GEOMETRY_TYPE,GM_SRID,GM_MINX,GM_MINY,GM_MAXX,GM_MAXY)");
		sql+=string("Values(?,?,?,?,?,?,?,?)");

		sqlite3_stmt* stmt  = NULL;
		hr = sqlite3_prepare_v2(DbConnection,sql.c_str(),-1,&stmt,NULL);
		if(hr!=SQLITE_OK)
		{
			return NULL;
		}

		sqlite3_bind_text(stmt,1,layerName.c_str(),-1,SQLITE_STATIC);
		sqlite3_bind_text(stmt,2,tableName.c_str(),-1,SQLITE_STATIC);
		sqlite3_bind_int(stmt,3,(int)pLayerDefn->GetLayerType());
		sqlite3_bind_text(stmt,4,"unknown",7,SQLITE_STATIC);
		sqlite3_bind_double(stmt,5,0.0);
		sqlite3_bind_double(stmt,6,0.0);
		sqlite3_bind_double(stmt,7,0.0);
		sqlite3_bind_double(stmt,8,0.0);

		hr = sqlite3_step(stmt);
		if(hr!=SQLITE_DONE)
		{
			return NULL;
		}

		GBox2dd bounds(0,0,0,0);
		GVectorDataLayerSQLite* pLayer = new GVectorDataLayerSQLite(this,layerName,bounds,pLayerDefn);
		Layers.push_back(pLayer);

		return pLayer;
	}

	bool	GVectorDataSourceSQLite::DeleteLayer(const string& name)
	{
		return false;
	}
	/*
	ÝÚû«:GM_LAYER_REGISTER_TABLE		
	GM_LAYER_ID	  :int
	GM_LAYER_NAME :wchar(255)
	GM_LAYER_TABLE_NAME:wchar(255)
	GM_LAYER_SPATIAL_INDEX_TYPE:bool
	GM_LAYER_SRID:int
	GM_LAYER_MINX:double
	GM_LAYER_MINY:double
	GM_LAYER_MAXX:double
	GM_LAYER_MAXY:double
	*/
	//wstring g_conn_header("Provider=Microsoft.ACE.OLEDB.12.0;Data Source=");
	GVectorDataSourceSQLite* GVectorDataSourceSQLite::Create(const string& file,const string& name)
	{

		sqlite3* db = NULL;
		string uri = string("file:") + file+"?encoding=utf-8";
		auto hr = sqlite3_open_v2(uri.c_str(), &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE|SQLITE_OPEN_URI, NULL);
		if(hr==SQLITE_OK)
		{
			bool bCreate=true;
			char sqlQuery[1024];
			snprintf(sqlQuery,1024,"SELECT * FROM GM_LAYER_REGISTER_TABLE WHERE 1=0");
			hr = sqlite3_exec(db, sqlQuery, NULL, NULL, NULL);
			if(hr==SQLITE_OK)
			{
				bCreate=false;
			}

			if(bCreate)
			{
				string sql=
					string("CREATE TABLE GM_LAYER_REGISTER_TABLE (")
					+	string("GM_ID integer primary key autoincrement,")
					+	string("GM_NAME text(255) ,")
					+	string("GM_TABLE_NAME text(255),")
					+	string("GM_GEOMETRY_TYPE integer,")
					+	string("GM_SRID text,")
					+	string("GM_MINX real,")
					+	string("GM_MINY real,")
					+	string("GM_MAXX real,")
					+	string("GM_MAXY real,")
					+	string("GM_MEMO blob")
					+	string(")");
				
				hr = sqlite3_exec(db, sql.c_str(), NULL, NULL, NULL);
				if(hr!=SQLITE_OK)
				{
                    sqlite3_close(db);
					return NULL;
				}
			}
			GVectorDataSourceSQLite* pDataSource = new GVectorDataSourceSQLite(name,db);
			pDataSource->Open();
			return pDataSource;
		}
		else
		{
			return NULL;
		}

	}

	GVectorDataSourceSQLite* GVectorDataSourceSQLite::Open(const string& file,const string& name)
	{
        if (!std::filesystem::exists(file))
        {
            return NULL;
        }

        sqlite3* db = NULL;
		string uri = string("file:") + file+"?encoding=utf-8";
		auto hr = sqlite3_open_v2(uri.c_str(), &db, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE|SQLITE_OPEN_URI, NULL);
		if(hr==SQLITE_OK)
		{
			string sqlQuery = string("select * from GM_LAYER_REGISTER_TABLE where 1=0");
			hr = sqlite3_exec(db, sqlQuery.c_str(), NULL, NULL, NULL); 
            if(hr==SQLITE_OK)
            {
                GVectorDataSourceSQLite* pDataSource = new GVectorDataSourceSQLite(name,db);
                pDataSource->Open();

                return pDataSource;
            }
            else
            {
                sqlite3_close(db);
                return NULL;
            }
		}
		else
		{
			return NULL;
		}
	}

  
	void GVectorDataSourceSQLite::Open()
	{
		string sql("SELECT GM_ID,GM_NAME,GM_TABLE_NAME,GM_GEOMETRY_TYPE,\
                    GM_SRID,GM_MINX,GM_MINY,GM_MAXX,GM_MAXY \
                    FROM GM_LAYER_REGISTER_TABLE");

        sqlite3_stmt* layerRs = NULL;
        int hr = sqlite3_prepare_v2(DbConnection, sql.c_str(), -1, &layerRs, NULL);
        assert(hr == SQLITE_OK);
		while(sqlite3_step(layerRs)==SQLITE_ROW)
		{		
			u32	id		= sqlite3_column_int(layerRs, 0);
			string layerName = string((char*)sqlite3_column_text(layerRs, 1));	
			string tableName = string((char*)sqlite3_column_text(layerRs, 2));
			u32			geometryType = sqlite3_column_int(layerRs, 3);
			string		srid = string((char*)sqlite3_column_text(layerRs, 4));

			f64 minx	= sqlite3_column_double(layerRs, 5);
			f64 miny	= sqlite3_column_double(layerRs, 6);
			f64 maxx	= sqlite3_column_double(layerRs, 7);
			f64 maxy	= sqlite3_column_double(layerRs, 8);


            
			string sql=string("PRAGMA table_info(")+tableName+string(")");
            sqlite3_stmt* tableRs = NULL;
			hr = sqlite3_prepare_v2(DbConnection, sql.c_str(), -1, &tableRs, NULL);
			assert(hr == SQLITE_OK);
			GVectorDataLayerDefn* pLayerDefn = GVectorDataLayerDefn::Create((GVectorDataLayer::EnumVectorLayerType)geometryType);
			while(sqlite3_step(tableRs)==SQLITE_ROW)
			{	
                int cid = sqlite3_column_int(tableRs, 0);
				const char* fieldName1 = (char*)sqlite3_column_text(tableRs, 1);
                string fieldName = string((char*)sqlite3_column_text(tableRs, 1));
				if(fieldName.find("GM_")!=string::npos)
					continue;
                string ft = string((char*)sqlite3_column_text(tableRs, 2));
				GFieldDefn::EnumFieldType fieldType;
				u32 size;
				GSqlHelper::parseSqliteFieldTypeAndSize(ft, fieldType, size);
				pLayerDefn->AddField(fieldName,fieldType,size); // Changed from pLayerDefn->AddField(string_to_wstring(fieldName),fieldType,size);
            }

			
			GVectorDataLayerSQLite* pDataLayer = new GVectorDataLayerSQLite(this,
													layerName,
													GBox2dd(minx,miny,maxx,maxy),
													pLayerDefn);
			pDataLayer->CRSDefn = srid;
			pLayerDefn->Release();
			Layers.push_back(pDataLayer);
			sqlite3_finalize(tableRs);
			
		}
		sqlite3_finalize(layerRs);
	}

	sqlite3* GVectorDataSourceSQLite::GetDBConnection()
	{
		return DbConnection;
	}

	string GVectorDataSourceSQLite::GetValidLayerName(const string& baseName)
	{
		char fixName[16];
		memset(fixName,0,sizeof(char)*16);
		u32 nFix=0;			
		string sqlQuery= string("select * from GM_LAYER_REGISTER_TABLE where GM_NAME=?");
		sqlite3_stmt* smt = NULL;
		auto hr = sqlite3_prepare_v2(DbConnection, sqlQuery.c_str(), -1, &smt, NULL);
		assert(hr == SQLITE_OK);
		while(1)
		{	
			string name = baseName;
			if(nFix>0)
			{
				name+=std::to_string(nFix);
			}
			sqlite3_bind_text(smt, 1, name.c_str(), -1, SQLITE_STATIC);
			hr = sqlite3_step(smt);
			if(hr==SQLITE_ROW)
			{
				sqlite3_reset(smt);
				sqlite3_clear_bindings(smt);
				nFix++;
				continue;
			}
			else
			{
				sqlite3_finalize(smt);
				return name;
			}
		}
		return baseName;
	}

	//////////////////////////////////////////////////////////////////////////////////////
	GVectorDataSource*  CreateVectorDataSourceSQLite(const char* file,const char* name)
	{
		return GVectorDataSourceSQLite::Create(file,name);
	}

	GVectorDataSource*  OpenVectorDataSourceSQLite(const char* file,const char* name)
	{
		return GVectorDataSourceSQLite::Open(file,name);
	}
}