#ifndef __GVectorDataQuerySQLite_H__
#define __GVectorDataQuerySQLite_H__

#include "GVectorDataCommand.h"
#include "sqliteInclude.h"

namespace gcore{

	class GVectorDataLayerSQLite;

	class GVectorDataQuerySQLite:public GVectorDataQuery
	{
	public:
		GVectorDataQuerySQLite(GVectorDataLayerSQLite* pDataLayer,bool geomertyField);
		//!析构函数
		~GVectorDataQuerySQLite(void);
		
		//!执行查询
		virtual GVectorDataQueryResult* Execute();	
		//!调试绘制
		//virtual void DrawDebug(gcoreDrawing* pDrawing,EnumSpatialFilterType filterType,GGeometry* filter);
		//!数据层获取
	protected:  
		//!
		virtual GVectorDataLayer* GetDataLayer();

		friend class GVectorDataQueryResultSQLite;

	private:
		GVectorDataLayerSQLite*	  DataLayerSQLite;
	};

}

#endif
