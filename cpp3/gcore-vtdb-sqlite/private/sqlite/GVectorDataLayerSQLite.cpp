#include "GVectorDataLayerSQLite.h"
#include "GVectorDataSourceSQLite.h"
#include "GVectorDataLayerDefn.h"
#include "GVectorDataInsertSQLite.h"
#include "GVectorDataQuerySQLite.h"
#include "sqliteInclude.h"
#include "GRtVisitor.h"
#include "GRtLeaf.h"
#include "GSqlHelper.h"
#include <assert.h>
namespace gcore
{

	GVectorDataLayerSQLite::GVectorDataLayerSQLite(GVectorDataSourceSQLite *pDataSource, const string &name, const GBox2dd &bounds, GVectorDataLayerDefn *pLayerDefn)
		: GVectorDataLayer(name)
	{

		LayerType = pLayerDefn->GetLayerType();

		for (int i = 0; i < pLayerDefn->GetFieldCount(); i++)
		{
			GFieldDefn *pDef = pLayerDefn->GetFieldDef(i);
			FieldDefList.push_back(pDef);
			pDef->AddRef();
		}
		DataSource = pDataSource;

		BoundingBox = bounds;
		DefaultMapQuery = NULL;
		RTree = NULL;

		RtMinChildCount = 0;
		RtMaxChildCount = 0;
		RtMinItemCount = 0;
		RtMaxItemCount = 0;
		RtNextId = 0;
	}

	GVectorDataLayerSQLite::~GVectorDataLayerSQLite(void)
	{
		if (DefaultMapQuery)
			DefaultMapQuery->Release();

		if (RTree)
		{
			RTree->uninitialize();
			delete RTree;
		}

		for (vector<GQRtItem *>::iterator it = QItems.begin(); it != QItems.end(); it++)
		{
			delete (*it);
		}
	}

	GVectorDataSource *GVectorDataLayerSQLite::GetDataSource()
	{
		return DataSource;
	}

	GVectorDataSourceSQLite *GVectorDataLayerSQLite::GetDataSourceSQLite()
	{
		return DataSource;
	}

	//! 得到图层类型
	GVectorDataLayer::EnumVectorLayerType GVectorDataLayerSQLite::GetLayerType()
	{
		return LayerType;
	}

	//! 得到包围盒
	const GBox2dd &GVectorDataLayerSQLite::GetBoundingBox()
	{
		return BoundingBox;
	}

	const u32 _RtMinChildCount = 8;
	const u32 _RtMaxChildCount = 16;
	const u32 _RtMinItemCount = 8;
	const u32 _RtMaxItemCount = 16;

	class GmIKWriter : public rtree::IRtVisitor
	{
		sqlite3_stmt *Command;
		IProgressUI *UI;
		u32 idx;

	public:
		GmIKWriter(sqlite3_stmt *command)
		{
			Command = command;
			idx = 0;
		}

		virtual bool executeFilter(const rect<f32> &bound)
		{
			return true;
		}

		virtual s32 getTargetLevel()
		{
			return -1;
		}

		virtual void visitNode(rtree::GRtNode *node, vector<rtree::GRtNode *> &path)
		{
			if (node->isLeaf())
			{
				rtree::GRtLeaf *pLeaf = static_cast<rtree::GRtLeaf *>(node);
				vector<rtree::GRtItem> &items = pLeaf->getItems();
				for (vector<rtree::GRtItem>::iterator it = items.begin();
					 it != items.end(); it++)
				{
					rtree::GRtItem &item = *it;
					u32 id = item.Item->getId();

					sqlite3_bind_int(Command, 1, item.IndexKey);
					sqlite3_bind_int(Command, 2, id);

					int result = sqlite3_step(Command);
					assert(result == SQLITE_DONE);
					sqlite3_reset(Command);
					sqlite3_clear_bindings(Command);
					idx++;
					if(idx % 100 == 0)
					   std::cout<<idx<<"...";
				}
			}
		}
	};

		//!
		void GVectorDataLayerSQLite::setCRSDefn(const std::string& crs)
		{
			CRSDefn = crs;
			DataSource->change_layer_crs(this,crs);
		}
		
		//
		std::string GVectorDataLayerSQLite::getCRSDefn()
		{
			return CRSDefn;
		}


	void GVectorDataLayerSQLite::UpdateSpatialIndex(IProgressUI *pUI)
	{
		if (RTree)
		{
			RTree->uninitialize();
			delete RTree;
		}
		
		sqlite3 *db = GetDataSourceSQLite()->GetDBConnection();
		GBox2dd box(1e10, 1e10, -1e10, -1e10);
		sqlite3_stmt *command = NULL;
		int counter = 0;

		{

			RtNextId = 0;

			RTree = new rtree::GRTree();
			RTree->initialize(this, _RtMinChildCount, _RtMaxChildCount, _RtMinItemCount, _RtMaxItemCount);

			for (vector<GQRtItem *>::iterator it = QItems.begin(); it != QItems.end(); it++)
			{
				delete (*it);
			}
			QItems.clear();

			string sql =
				string("select GM_ID,GM_MINX,GM_MINY,GM_MAXX,GM_MAXY,GM_QCODE from GM_") + Name;

			int hr = sqlite3_prepare_v2(db, sql.c_str(), -1, &command, NULL);
			if (hr != SQLITE_OK)
			{
				printf("Failed to prepare statement: %s\n", sqlite3_errmsg(db));
				return;
			}
			std::cout <<Name << "..." <<  "正在构建R树... " << endl;

			while (sqlite3_step(command) == SQLITE_ROW)
			{
				u32 id = sqlite3_column_int(command, 0);
				f64 minx = sqlite3_column_double(command, 1);
				f64 miny = sqlite3_column_double(command, 2);
				f64 maxx = sqlite3_column_double(command, 3);
				f64 maxy = sqlite3_column_double(command, 4);

				box.AddRectangle(GBox2dd(minx, miny, maxx, maxy));
				GQRtItem *item = new GQRtItem(id, rect<f32>(minx, miny, maxx, maxy));

				const void *vArray = sqlite3_column_blob(command, 5);
				int size = sqlite3_column_bytes(command, 5);
				if (size > 0)
					memcpy(item->getQCODE(), vArray, sizeof(QCODE));

				RTree->insertItem(item);
				QItems.push_back(item);

				counter++;
				if(counter % 100 == 0)
					std::cout <<counter<<"...";
					std::cout.flush();
			}
			sqlite3_finalize(command);
		}

		{
			string sql =
				string("update  GM_LAYER_REGISTER_TABLE set GM_MINX=?,GM_MINY=?,GM_MAXX=?,GM_MAXY=? where GM_NAME='") + Name + string("'");

			int hr = sqlite3_prepare_v2(db, sql.c_str(), -1, &command, NULL);
			assert(hr == SQLITE_OK);

			sqlite3_bind_double(command, 1, box.MinEdge.X);
			sqlite3_bind_double(command, 2, box.MinEdge.Y);
			sqlite3_bind_double(command, 3, box.MaxEdge.X);
			sqlite3_bind_double(command, 4, box.MaxEdge.Y);

			BoundingBox = box;
			sqlite3_step(command);
			sqlite3_finalize(command);
		}

		RTree->BuildIndexKey();
		
		std::cout <<Name << "==>" <<  "R树构建完成!" << endl;
		std::cout <<Name << "..." <<  "正在回写Index ID... " << endl;
		{
			string sql = string("update GM_") + Name + string(" set GM_IK=? where GM_ID=?");
			int hr = sqlite3_prepare_v2(db, sql.c_str(), -1, &command, NULL);
			assert(hr == SQLITE_OK);

			GmIKWriter ikWriter(command);
			RTree->visitDepthFirst(&ikWriter);
		}
		std::cout <<Name << "..." <<  "回写Index ID完成" << endl;
		
	}

	//! 得到空间索引类型
	GVectorDataLayer::EnumSpatialIndexType GVectorDataLayerSQLite::GetSpatialIndexType()
	{
		if (RTree)
		{
			return GVectorDataLayer::SIT_RTREE;
		}
		else
		{
			return GVectorDataLayer::SIT_NONE;
		}
	}

	GVectorDataQuery *GVectorDataLayerSQLite::CreateQueryCommand(bool bGeometry)
	{
		GVectorDataQuerySQLite *pQuery = new GVectorDataQuerySQLite(this, bGeometry);
		return pQuery;
	}

	//! 创建地图绘制查询命令
	GVectorDataQuery *GVectorDataLayerSQLite::CreateMapDrawingQueryCommand()
	{
		return new GVectorDataQuerySQLite(this, true);
	}

	//! 创建插入命令
	GVectorDataInsert *GVectorDataLayerSQLite::CreateInsertCommand()
	{
		return new GVectorDataInsertSQLite(this);
	}

	//! çûç§RTree
	rtree::GRTree *GVectorDataLayerSQLite::GetRTree()
	{
		return RTree;
	}

	//////////////////////////////////////////////////////////////
	//				IRTreeSite
	//////////////////////////////////////////////////////////////
	rtree::GRtNode *GVectorDataLayerSQLite::loadNode(rtree::GRTree *owner, u32 id)
	{
		return NULL;
	}

	void GVectorDataLayerSQLite::save()
	{
	}

	void GVectorDataLayerSQLite::deleteNode(rtree::GRtNode *node)
	{
	}

	void GVectorDataLayerSQLite::addNode(rtree::GRtNode *node)
	{
	}

	bool GVectorDataLayerSQLite::isInitialized()
	{
		return true;
	}

	u32 GVectorDataLayerSQLite::nextId()
	{
		RtNextId++;
		return RtNextId;
	}

	void GVectorDataLayerSQLite::getInitialParams(u32 &rootId, u32 &minChildCount, u32 &maxChildCount, u32 &minItemCount, u32 &maxItemCount)
	{
	}

	void GVectorDataLayerSQLite::initialize(u32 minChildCount, u32 maxChildCount, u32 minItemCount, u32 maxItemCount)
	{
	}

}
