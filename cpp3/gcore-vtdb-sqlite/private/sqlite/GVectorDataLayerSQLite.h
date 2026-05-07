#ifndef __G_VECTOR_DATA_LAYER_SQLite_H__
#define __G_VECTOR_DATA_LAYER_SQLite_H__

#include "GCoreBase.h"
#include "sqliteInclude.h"
#include "GVectorDataLayer.h"
#include "GRtree.h"
#include "GRtDefs.h"
#include "GQindex.h"

using namespace gcore::rtree;


namespace gcore{

	class GVectorDataQuerySQLite;
	class GVectorDataSourceSQLite;
	class GVectorDataLayerDefn;

	//!SQLite图层
	class GVectorDataLayerSQLite:public GVectorDataLayer,public rtree::IRTreeSite
	{
	public:
		//!构造函数
		GVectorDataLayerSQLite(GVectorDataSourceSQLite* pDataSource,const string& name,const GBox2dd& bounds,GVectorDataLayerDefn* pLayerDefn);
		//!析构函数
		~GVectorDataLayerSQLite(void);
		//!数据源获取
		virtual GVectorDataSource* GetDataSource();
		//!图层类型获取
		virtual EnumVectorLayerType GetLayerType();
		//!控件索引更新和进度条
		virtual void UpdateSpatialIndex(IProgressUI* pUI);
		//!控件索引类型
		EnumSpatialIndexType		GetSpatialIndexType();
		//!获取包围盒
		virtual const GBox2dd& 		GetBoundingBox();
		//!创建查询命令
		virtual GVectorDataQuery*   CreateQueryCommand(bool bGeometry);
		//!创建绘图查询命令
		virtual GVectorDataQuery*   CreateMapDrawingQueryCommand();
		//!插入命令创建
		virtual GVectorDataInsert*  CreateInsertCommand();
		//!
		virtual void setCRSDefn(const std::string& crs);
		//
		virtual std::string getCRSDefn();

	public:
		//////////////////////////////////////////////////////////////
		//				IRTreeSite
		//////////////////////////////////////////////////////////////
		virtual rtree::GRtNode* loadNode(rtree::GRTree* owner,u32 id);

		virtual void save();

		virtual void deleteNode(rtree::GRtNode* node);

		virtual void addNode(rtree::GRtNode* node);

		virtual bool isInitialized();

		virtual u32 nextId();

		virtual void getInitialParams(u32& rootId,u32& minChildCount,u32& maxChildCount,u32& minItemCount,u32& maxItemCount);

		virtual void initialize(u32 minChildCount,u32 maxChildCount,u32 minItemCount,u32 maxItemCount);
	private:
		string 			    GetSqlTableName();
		virtual GVectorDataSourceSQLite* GetDataSourceSQLite();
		sqlite3_stmt*		CreateSqlCommand();
		rtree::GRTree*		GetRTree();
		friend class GVectorDataInsertSQLite;
		friend class GVectorDataQuerySQLite;
		friend class GVectorDataSourceSQLite;

	public:
		class GQRtItem:public IRtItem
		{
		public:
			GQRtItem(u32 id,const rect<f32>& bound)
			{
				mId = id;
				mBound = bound;
			}
			virtual u32			getId(){return mId;}
			virtual rect<f32>	getBound(){return mBound;}
			virtual void		setOwner(GRtLeaf* leaf,u32 index){mOwner = leaf;mOwnerIndex = index;}
			virtual GRtLeaf*	getOwner(){return mOwner;}
			virtual u32			getOwnerIndex(){return mOwnerIndex;}
			QCODE*				getQCODE(){return &mQCODE;}
		private:
			u32					mId;
			rect<f32>			mBound;
			GRtLeaf*			mOwner;
			u16					mOwnerIndex;
			QCODE				mQCODE;
		};

	private:
		vector<GVectorDataQuerySQLite*>  MapDrawingQueryCache;
		GVectorDataSourceSQLite*		 DataSource;
		GBox2dd				 	 		 BoundingBox;
		GVectorDataQuerySQLite*		 	 DefaultMapQuery;
		rtree::GRTree*				     RTree;
		vector<GQRtItem*>			     QItems;
		string 						     CRSDefn;

		//////////////////////////////////////////////////
		u32							RtMinChildCount;
		u32							RtMaxChildCount;
		u32							RtMinItemCount;
		u32							RtMaxItemCount;
		u32							RtNextId;
	};

}


#endif
