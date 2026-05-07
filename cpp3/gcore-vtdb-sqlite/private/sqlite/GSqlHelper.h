#ifndef __G_SQL_HELPER_H__
#define __G_SQL_HELPER_H__
#include "GCoreBase.h"
#include "GFieldDefn.h"
#include "sqliteInclude.h"

#include <string>
#include <locale>
#include <codecvt>
#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <cstring>

namespace gcore
{
	// wstring（UTF-16）转 string（UTF-8）
	inline std::string wstring_to_string(const std::wstring &wstr)
	{
		// 定义 UTF-16 转 UTF-8 的转换器
		std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
		try
		{
			return conv.to_bytes(wstr);
		}
		catch (const std::range_error &e)
		{
			std::cerr << "转换失败：" << e.what() << std::endl;
			return "";
		}
	}

	inline std::wstring string_to_wstring(const std::string &str)
	{
		std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
		return conv.from_bytes(str);
	}

	class GSqlHelper
	{
	public:
		static string GetSqlStatementOfField(const string &fieldName, GFieldDefn::EnumFieldType fieldType, u32 fieldSize)
		{
			string wstrSize=std::to_string(fieldSize);
			string fnName = fieldName;

			switch (fieldType)
			{
			case GFieldDefn::ftInteger:
				return fnName + " INTEGER";
			case GFieldDefn::ftReal:
				return fnName + " FLOAT";
			case GFieldDefn::ftTextW:
				if (fieldSize != 0 && fieldSize != 0xFFFFFFFF)
				{
					return fnName + " NVARCHAR(" + wstrSize + ")";
				}
				else
				{
					return fnName + " NTEXT";
				}
			case GFieldDefn::ftText:
			{
				if (fieldSize != 0 && fieldSize != 0xFFFFFFFF)
				{
					return fnName + " VARCHAR(" + wstrSize + ")";
				}
				else
				{
					return fnName + " TEXT";
				}
			}
			case GFieldDefn::ftDateTime:
				return fnName + " DATETIME";
			case GFieldDefn::ftBinary:
				return fnName + " BLOB";
			case GFieldDefn::ftGeometry:
				return fnName + " BLOB";
			default:
				return string("");
			}
		}

		static bool parseSqliteFieldTypeAndSize(const string &fieldType, GFieldDefn::EnumFieldType &type, u32 &size)
		{
			if (fieldType.empty())
				return false;
			string ft = fieldType;
			std::transform(ft.begin(), ft.end(), ft.begin(), [](unsigned char c)
						   { return std::tolower(c); });
			if (ft == "integer" || ft == "int" || ft == "smallint" || ft == "bigint" || ft == "tinyint")
			{
				type = GFieldDefn::ftInteger;
				size = 4;
				return true;
			}
			else if (ft == "real" || ft == "float" || ft == "double" || ft == "numeric" || ft == "decimal")
			{
				type = GFieldDefn::ftReal;
				size = 8;
				return true;
			}
			else if (ft == "text")
			{
				type = GFieldDefn::ftText;
				size = -1;
				return true;
			}
			else if (ft == "ntext")
			{
				type = GFieldDefn::ftText;
				size = -1;
				return true;
			}
			else if (ft == "blob")
			{
				type = GFieldDefn::ftBinary;
				size = -1;
				return true;
			}
			else if (ft.find("nvarchar") != string::npos)
			{
				type = GFieldDefn::ftTextW;
				size_t begin = ft.find("(");
				size_t end = ft.find(")");
				if (begin != string::npos && end != string::npos)
				{
					string sizeStr = ft.substr(begin + 1, end - begin - 1);
					size = std::stoi(sizeStr);
				}
				return true;
			}
			else if (ft.find("varchar") != string::npos)
			{
				type = GFieldDefn::ftText;
				size_t begin = ft.find("(");
				size_t end = ft.find(")");
				if (begin != string::npos && end != string::npos)
				{
					string sizeStr = ft.substr(begin + 1, end - begin - 1);
					size = std::stoi(sizeStr);
				}
				return true;
			}
			return false;
		}
	};
}
#endif