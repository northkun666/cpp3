#include "GVectorDataInsertSQLite.h"
#include "GVectorDataLayerSQLite.h"
#include "GVectorDataSourceSQLite.h"
#include "GGeometry.h"
#include "GSqlHelper.h"
#include <assert.h>

namespace gcore
{

	GVectorDataInsertSQLite::GVectorDataInsertSQLite(GVectorDataLayerSQLite *pDataLayer)
	{
		Layer = pDataLayer;
		string tableName = string("GM_") + Layer->GetName();

		string insertSql =
			string("insert into ") + tableName + string("( GM_MINX,GM_MINY,GM_MAXX,GM_MAXY,GM_QCODE");

		string valueSql =
			string("values(?,?,?,?,?,?");

		for (int i = 0; i < Layer->GetFieldCount(); i++)
		{
			GFieldDefn *pDef = Layer->GetFieldDef(i);
			insertSql += string(",") + pDef->GetName() + string("");
			valueSql += string(",?");
		}

		insertSql += string(",GM_GEOMETRY)");
		valueSql += string(")");
		Sql = insertSql + valueSql;

		int hr = sqlite3_prepare_v2(Layer->GetDataSourceSQLite()->GetDBConnection(), Sql.c_str(), -1, &Command, NULL);
		assert(hr == SQLITE_OK);
		Geometry = NULL;
		GeomField = 6 + Layer->GetFieldCount();

		MemFile = GMemoWriteFile::Create();
	}

	GVectorDataInsertSQLite::~GVectorDataInsertSQLite(void)
	{
		if (Geometry)
			Geometry->Release();

		MemFile->Release();
	}

	void GVectorDataInsertSQLite::SetGeometry(GGeometry *pGeometry)
	{

		if (Geometry)
		{
			Geometry->Release();
			Geometry = NULL;
		}
		Geometry = pGeometry;
		Geometry->AddRef();

		// build qcode
		if (pGeometry->GetGeometryType() != GGeometry::GT_POINT)
		{
			QCode = Layer->GetDataSourceSQLite()->QCodeRasterizer->RasterizeGeometry(pGeometry);
			GQIndexRasterizer *ras = Layer->GetDataSourceSQLite()->QCodeRasterizer;

			GBox2dd box = pGeometry->GetBoundingBox();
			double a = box.GetHeight() * box.GetWidth();
			double b = 0;
			double cs = ras->GetLevelPixelSize(QCode.LEVEL);
			cs *= cs;
			for (int iy = 0; iy < 8; iy++)
			{
				for (int ix = 0; ix < 8; ix++)
				{
					if (GQIndexRasterizer::GetIndexPixelFlag(&QCode, ix, iy))
					{
						b += cs;
					}
				}
			}
		}
	}

	int fvariant_to_integer(const fvariant_t &val)
	{
		if (val.index() == 0)
			return 0;
		else if (val.index() == 1)
			return std::get<int>(val);
		else if (val.index() == 2)
			return (int)std::get<double>(val);
		else if (val.index() == 3)
		{
			string str = std::get<std::string>(val);
			return std::stoi(str);
		}
		else if (val.index() == 4)
		{
			wstring str = std::get<std::wstring>(val);
			return std::stoi(wstring_to_string(str.c_str()));
		}
		else
			return 0;
	}

	double fvariant_to_double(const fvariant_t &val)
	{
		if (val.index() == 0)
			return 0.0;
		else if (val.index() == 1)
			return std::get<int>(val);
		else if (val.index() == 2)
			return std::get<double>(val);
		else if (val.index() == 3)
		{
			string str = std::get<std::string>(val);
			return std::stod(str);
		}
		else if (val.index() == 4)
		{
			wstring str = std::get<std::wstring>(val);
			return std::stod(wstring_to_string(str.c_str()));
		}
		else
			return 0.0;
	}

	string fvariant_to_string(const fvariant_t &val)
	{
		if (val.index() == 0)
			return "";
		else if (val.index() == 1)
			return std::to_string(std::get<int>(val));
		else if (val.index() == 2)
			return std::to_string(std::get<double>(val));
		else if (val.index() == 3)
			return std::get<std::string>(val);
		else if (val.index() == 4)
			return wstring_to_string(std::get<std::wstring>(val));
		else
			return "";
	}

	wstring fvariant_to_wstring(const fvariant_t &val)
	{
		if (val.index() == 0)
			return L"";
		else if (val.index() == 1)
			return string_to_wstring(std::to_string(std::get<int>(val)));
		else if (val.index() == 2)
			return string_to_wstring(std::to_string(std::get<double>(val)));
		else if (val.index() == 3)
			return string_to_wstring(std::get<std::string>(val));
		else if (val.index() == 4)
			return std::get<std::wstring>(val);
		else
			return L"";
	}

#include <sqlite3.h>
#include <string>
#include <codecvt>
#include <locale>
#include <cstring>

	void bind_utf16_string(sqlite3_stmt *stmt, int index, const std::wstring &wstr)
	{
#ifdef _WIN32
		// Windows: wchar_t 已经是 UTF-16
		const wchar_t *utf16_data = wstr.c_str();
		sqlite3_bind_text16(stmt, index,
							utf16_data,
							wstr.size() * sizeof(wchar_t), // 字节数
							SQLITE_TRANSIENT);
#else
		// Linux/macOS: 需要转换 wchar_t (UTF-32) -> UTF-16

		// 使用 codecvt 转换
		std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
		std::u16string utf16_str = converter.from_bytes(
			std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(wstr));

		sqlite3_bind_text16(stmt, index,
							utf16_str.c_str(),
							utf16_str.size() * sizeof(char16_t), // 字节数
							SQLITE_TRANSIENT);
#endif
	}

	//! 设置字段
	void GVectorDataInsertSQLite::SetFieldValue(u32 index, const fvariant_t &val)
	{
		auto pField = Layer->GetFieldDef(index);
		assert(pField);
		index += 6;
		if (pField->GetFieldType() == GFieldDefn::ftInteger)
		{
			int value = fvariant_to_integer(val);
			sqlite3_bind_int(Command, index, value);
		}
		else if (pField->GetFieldType() == GFieldDefn::ftReal)
		{
			double value = fvariant_to_double(val);
			sqlite3_bind_double(Command, index, value);
		}
		else if (pField->GetFieldType() == GFieldDefn::ftText)
		{
			string value = fvariant_to_string(val);
			sqlite3_bind_text(Command, index, value.c_str(), -1, SQLITE_TRANSIENT);
		}
		else if (pField->GetFieldType() == GFieldDefn::ftTextW)
		{
			wstring value = fvariant_to_wstring(val);
			//sqlite3_bind_text16(Command, index, value.c_str(), -1, SQLITE_TRANSIENT);
			bind_utf16_string(Command, index, value);
		}
		else
		{
			assert(false); // we don't support other type now!
		}
	}

	//! 你到的
	void GVectorDataInsertSQLite::SetFieldValue(const string &fieldName, const fvariant_t &val)
	{
		for (int i = 0; i < Layer->GetFieldCount(); i++)
		{
			GFieldDefn *pDef = Layer->GetFieldDef(i);
			if (pDef->GetName() == fieldName)
			{
				SetFieldValue(i, val);
				return;
			}
		}
	}

	//! 执行
	void GVectorDataInsertSQLite::Execute()
	{
		GBox2dd box = Geometry->GetBoundingBox();

		sqlite3_bind_double(Command, 1, box.MinEdge.X);
		sqlite3_bind_double(Command, 2, box.MinEdge.Y);
		sqlite3_bind_double(Command, 3, box.MaxEdge.X);
		sqlite3_bind_double(Command, 4, box.MaxEdge.Y);
		sqlite3_bind_blob(Command, 5, &QCode, sizeof(QCODE), SQLITE_TRANSIENT);

		MemFile->Reset();
		GGeometry::SaveToStream(Geometry, MemFile);
		sqlite3_bind_blob(Command, GeomField, MemFile->GetBuffer(), MemFile->GetDataSize(), SQLITE_TRANSIENT);

		int hr = sqlite3_step(Command);
		assert(hr == SQLITE_DONE);
		sqlite3_reset(Command);
		sqlite3_clear_bindings(Command);
	}

}
