#include "GVectorDataQuerySQLite.h"
#include "GVectorDataLayerSQLite.h"
#include "GVectorDataSourceSQLite.h"
#include "GFieldDefn.h"
#include "GRtLeaf.h"
#include "GRange.h"
#include "GSqlHelper.h"
#include "FileUtils.h"
#include <assert.h>
#include <algorithm>

namespace gcore
{

	std::wstring getUTF16Text(sqlite3_stmt *stmt, int column)
	{
		const void *data = sqlite3_column_text16(stmt, column);
		int bytes = sqlite3_column_bytes16(stmt, column);

		if (!data || bytes == 0)
		{
			return L"";
		}

#ifdef _WIN32
		// Windows: 直接转换为 wstring
		const wchar_t *wstr = static_cast<const wchar_t *>(data);
		int char_count = bytes / sizeof(wchar_t);
		return std::wstring(wstr, char_count);
#else
		// Linux/macOS: UTF-16 -> wstring (UTF-32)
		const char16_t *utf16 = static_cast<const char16_t *>(data);
		int char16_count = bytes / sizeof(char16_t);

		// 转换为 UTF-8
		std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
		std::string utf8 = converter.to_bytes(utf16, utf16 + char16_count);

		// UTF-8 -> wstring
		std::wstring_convert<std::codecvt_utf8<wchar_t>> to_wchar;
		return to_wchar.from_bytes(utf8);
#endif
	}

	class GVectorDataQueryResultSQLite : public GVectorDataQueryResult
	{
	public:
		GVectorDataQueryResultSQLite(GVectorDataQuerySQLite *pQuery, sqlite3_stmt *stmt, int geomField)
		{
			Query = pQuery;
			QueryStmt = stmt;
			GeomField = geomField;
			Dirty = true;
			Geometry = NULL;
			IsEof = false;
			IsBOF = true;

			int count = sqlite3_column_count(stmt);
			for (int i = 0; i < count; i++)
			{
				const char *name = sqlite3_column_name(stmt, i);
				const char *type = sqlite3_column_decltype(stmt, i);

				if (string(name).find("GM_") != string::npos)
					continue;

				// int   itype = sqlite3_column_type(stmt, i);
				GFieldDefn::EnumFieldType fieldType;
				u32 size;

				GSqlHelper::parseSqliteFieldTypeAndSize(type, fieldType, size);

				GFieldDefn *pDef = new GFieldDefn(name, fieldType, size);
				FieldsDef.push_back(pDef);
				ValueCache.push_back(fvariant_t());
			}
			// Reset();
		}

		~GVectorDataQueryResultSQLite()
		{
			for (int i = 0; i < FieldsDef.size(); i++)
			{
				FieldsDef[i]->Release();
			}
			if (Geometry)
			{
				Geometry->Release();
			}
			if (QueryStmt)
			{
				sqlite3_finalize(QueryStmt);
			}
		}

		void Reset() override
		{
			auto result2 = (GVectorDataQueryResultSQLite *)Query->Execute();
			if (QueryStmt)
			{
				sqlite3_finalize(QueryStmt);
			}
			QueryStmt = result2->QueryStmt;
			result2->QueryStmt = NULL;
			Dirty = true;
			IsEof = false;
			IsBOF = true;

			assert(false);
		}

		bool IsEOF() override
		{
			return IsEof;
		}

		bool MoveNext() override
		{
			int hr = sqlite3_step(QueryStmt);
			if (hr == SQLITE_ROW)
			{
				IsEof = false;
			}
			else
			{
				IsEof = true;
			}
			Dirty = true;
			if (!IsEof)
			{
				_update_cache_field_value();
			}
			return !IsEof;
		}

		u32 GetId() override
		{
			return (u32)(sqlite3_column_int64(QueryStmt, 0));
		}

		GGeometry *GetGeometry() override
		{
			if (Dirty && GeomField != -1)
			{
				u32 size = sqlite3_column_bytes(QueryStmt, GeomField);
				const void *pData = sqlite3_column_blob(QueryStmt, GeomField);
				GMemoReadFile *pReadFile = GMemoReadFile::Create(pData, size);

				if (Geometry)
					Geometry->Release();
				Geometry = GGeometry::CreateFromStream(pReadFile);
				pReadFile->Release();
				Dirty = false;
			}
			return Geometry;
		}

		const fvariant_t &GetFieldValue(u32 index) override
		{
			return ValueCache[index];
		}

		const fvariant_t &GetFieldValue(const string &fieldName) override
		{
			static fvariant_t nullValue;
			for (int i = 0; i < FieldsDef.size(); i++)
			{
				if (FieldsDef[i]->Name == fieldName)
				{
					return ValueCache[i];
				}
			}
			return nullValue;
		}

		virtual u32 GetFieldCount() override
		{
			return FieldsDef.size() - 1 - (GeomField != -1 ? 1 : 0);
		}

		GFieldDefn *GetFieldDef(u32 index) override
		{
			return FieldsDef.at(index);
		}

	private:
		void _update_cache_field_value()
		{

			for (int i = 0; i < FieldsDef.size(); i++)
			{
				auto type = FieldsDef[i]->GetFieldType();
				if (type == GFieldDefn::ftText)
				{
					ValueCache[i] = string((char *)sqlite3_column_text(QueryStmt, i + 1));
				}
				else if (type == GFieldDefn::ftTextW)
				{
					//std::u16string u16s = (char16_t *)sqlite3_column_text16(QueryStmt, i + 1);
					ValueCache[i] = getUTF16Text(QueryStmt, i + 1);
				}
				else if (type == GFieldDefn::ftInteger)
				{
					ValueCache[i] = sqlite3_column_int(QueryStmt, i + 1);
				}
				else if (type == GFieldDefn::ftReal)
				{
					ValueCache[i] = sqlite3_column_double(QueryStmt, i + 1);
				}
				// if(type==GFieldDefn::ftDateTime)
				// {
				// 	ValueCache[i]=sqlite3_column_text(QueryStmt, i);
				// }
			}
		}

	private:
		GVectorDataQuerySQLite *Query;
		sqlite3_stmt *QueryStmt;
		bool Dirty;
		int GeomField;
		vector<GFieldDefn *> FieldsDef;
		vector<fvariant_t> ValueCache;
		bool IsEof;
		bool IsBOF;
		GGeometry *Geometry;
	};

	//------------------------------------------------------------------------------------------
	GVectorDataQuerySQLite::GVectorDataQuerySQLite(GVectorDataLayerSQLite *pDataLayer, bool geomertyField)
		: GVectorDataQuery(geomertyField)
	{
		DataLayerSQLite = pDataLayer;
	}

	GVectorDataQuerySQLite::~GVectorDataQuerySQLite(void)
	{
	}
	//------------------------------------------------------------------------------------
	class QueryVisitor : public rtree::IRtVisitor
	{
	public:
		vector<GRange> Ranges;
		const rect<f32> &QueryBound;

	public:
		QueryVisitor(const rect<f32> &bound) : QueryBound(bound)
		{
		}
		virtual bool executeFilter(const rect<f32> &bound)
		{
			return bound.isRectCollided(QueryBound); //||QueryBound.isPointInside(bound.UpperLeftCorner)||QueryBound.isPointInside(bound.LowerRightCorner);
		}

		virtual s32 getTargetLevel()
		{
			return -1;
		}

		virtual void visitNode(rtree::GRtNode *node, vector<rtree::GRtNode *> &path)
		{
			rtree::GRtLeaf *pLeaf = static_cast<rtree::GRtLeaf *>(node);

			const rect<f32> &bound = pLeaf->getBound();

			vector<rtree::GRtItem> &items = pLeaf->getItems();
			if (QueryBound.isPointInside(bound.UpperLeftCorner) && QueryBound.isPointInside(bound.LowerRightCorner))
			{
				GRange range;
				range.a = items[0].IndexKey;
				range.b = items[items.size() - 1].IndexKey;
				Ranges.push_back(range);
				return;
			}

			u32 sz = items.size();
			GRange range;
			range.a = range.b = 0;
			for (u32 i = 0; i < sz; i++)
			{
				rtree::GRtItem &item = items[i];
				if (item.Item->getBound().isRectCollided(QueryBound) || QueryBound.isRectCollided(item.Item->getBound()))
				{
					u32 b = item.IndexKey;
					if (range.a == 0)
					{
						range.a = range.b = b;
					}
					if (b - range.b > 3)
					{
						Ranges.push_back(range);
						range.a = range.b = b;
					}
					else
					{
						range.b = b;
					}
				}
			}

			if (range.a != 0)
			{
				Ranges.push_back(range);
			}
		}
	};

	inline void combineRanges(vector<GRange> &ranges)
	{
		std::sort(ranges.begin(), ranges.end());
		u32 it = 0;
		static int MaxD = 10;
		static int MaxSize = 64;

		while (it < ranges.size() - 1)
		{
			u32 d = ranges[it + 1].a - ranges[it].b;
			if (d < MaxD)
			{
				ranges[it].b = ranges[it + 1].b;
				ranges.erase(ranges.begin() + it + 1);
			}
			else
			{
				it++;
			}
		}
		while (ranges.size() > MaxSize)
		{
			u32 size = ranges.size();
			u32 n = -1;
			u32 D = 1000000;
			for (u32 i = 0; i < size - 1; i++)
			{
				u32 d = ranges[i + 1].a - ranges[i].b;
				if (d < D)
				{
					D = d;
					n = i;
				}
			}
			if (n != -1)
			{
				ranges[n].b = ranges[n + 1].b;
				ranges.erase(ranges.begin() + n + 1);
			}
		}
	}

	string getRangeCondition(const GRange &range)
	{
		if (range.a == range.b)
			return string(" GM_IK=") + std::to_string(range.a);
		else
			return string(" GM_IK between ") + std::to_string(range.a) + string(" and ") + std::to_string(range.b);
	}

	//------------------------------------------------------------------------------------

	GVectorDataQueryResult *GVectorDataQuerySQLite::Execute()
	{
		auto layer = DataLayerSQLite;
		if(GetFieldCount()==0)
		{
			for(int i=0;i<layer->GetFieldCount();i++)
			{
				auto field = layer->GetFieldDef(i);
				AddField(field->GetName());
			}
		}

		string sql =
			string("select GM_ID");

		sqlite3_stmt *stmt = NULL;

		for (int i = 0; i < QueryFieldList.size(); i++)
		{
			sql += string(",") + QueryFieldList[i];
		}

		int geomField = -1;

		if (this->QueryGeometryField)
		{
			geomField = QueryFieldList.size() + 1;
			sql += string(",GM_GEOMETRY ");
		}

		sql += string(" from GM_") + DataLayerSQLite->GetName();
		if (SqlWhere.size() > 0 || SpatialFilter != NULL)
		{
			sql += string(" where ");
		}
		if (SqlWhere.size() > 0)
		{
			sql += SqlWhere;
		}
		if (SpatialFilter)
		{
			if (SqlWhere.size() > 0)
				sql += string(" and ");

			GBox2dd box = SpatialFilter->GetBoundingBox();
			if (DataLayerSQLite->GetRTree() == NULL)
			{
				char box_select[1024];
				snprintf(box_select, 1024, "( GM_MAXX>%f and GM_MAXY>%f and GM_MINX<%f and GM_MINY<%f )", box.MinEdge.X, box.MinEdge.Y, box.MaxEdge.X, box.MaxEdge.Y);
				sql += box_select;

				// sql += string("( GM_MAXX>? and GM_MAXY>? and GM_MINX<? and GM_MINY<? )");

				// int hr =  sqlite3_prepare_v2(DataLayerSQLite->GetDataSourceSQLite()->GetDBConnection(), sql.c_str(), -1, &stmt, NULL);
				// assert(hr==SQLITE_OK);
				// sqlite3_bind_double(stmt, 1, box.MinEdge.X);
				// sqlite3_bind_double(stmt, 2, box.MinEdge.Y);
				// sqlite3_bind_double(stmt, 3, box.MaxEdge.X);
				// sqlite3_bind_double(stmt, 4, box.MaxEdge.Y);
			}
			else
			{
				rect<f32> rect(box.MinEdge.X, box.MinEdge.Y, box.MaxEdge.X, box.MaxEdge.Y);
				QueryVisitor visitor(rect);
				DataLayerSQLite->GetRTree()->visitDepthFirst(&visitor);
				vector<GRange> &ranges = visitor.Ranges;
				if (ranges.size() > 0)
				{
					combineRanges(ranges);
					sql += getRangeCondition(ranges[0]);
					u32 count = ranges.size();
					for (u32 i = 1; i < count; i++)
					{
						sql += string(" or ") + getRangeCondition(ranges[i]);
					}
				}
				else
				{
					sql += string(" 1<0");
				}
				//
			}
		}
		int hr = sqlite3_prepare_v2(DataLayerSQLite->GetDataSourceSQLite()->GetDBConnection(), sql.c_str(), -1, &stmt, NULL);
		assert(hr == SQLITE_OK);
		return new GVectorDataQueryResultSQLite(this, stmt, geomField);
	}

	GVectorDataLayer *GVectorDataQuerySQLite::GetDataLayer()
	{
		return this->DataLayerSQLite;
	}
}
