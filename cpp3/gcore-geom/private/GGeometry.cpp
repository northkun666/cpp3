#include "GGeometry.h"
#include "GPoint.h"
#include "GLineString.h"
#include "GLinearRing.h"
#include "GPolygon.h"
#include "GMultiGeometry.h"
#include <string>
#include <vector>
#include <cctype>
#include <cstdlib>
namespace gcore{
	//! 
	GGeometry* GGeometry::CreateFromStream(IReadFile* pStream)
	{
		GGeometry::EnumGeometryType gtype;
		pStream->Read(&gtype,sizeof(gtype));
		
		if(gtype == GGeometry::GT_POINT)
		{
			GPoint* point=GPoint::Create(0);
			point->Load(pStream);
			return point;
		}
		else if(gtype==GGeometry::GT_LINE_STRING)
		{
			GLineString* lineString = GLineString::Create();
			lineString->Load(pStream);
			return lineString;
		}
		else if(gtype==GGeometry::GT_LINEAR_RING)
		{
			GLinearRing* linearRing = GLinearRing::Create();
			linearRing->Load(pStream);
			return linearRing;
		}
		else if(gtype==GGeometry::GT_POLYGON)
		{
			GPolygon* polygon = GPolygon::Create();
			polygon->Load(pStream);
			return polygon;
		}
		else if((gtype&GGeometry::GT_COLLECTION)==GGeometry::GT_COLLECTION)
		{
			GMultiGeometry* pMultiGeometry = GMultiGeometry::Create(gtype);
			pMultiGeometry->Load(pStream);
			return pMultiGeometry;
		}
		else
		{
			return NULL;
		}
	}
	//!
	void GGeometry::SaveToStream(GGeometry* pGeometry,IWriteFile* pStream)
	{	
		GGeometry::EnumGeometryType gtype;
		gtype = pGeometry->GetGeometryType();
		pStream->Write(&gtype,sizeof(gtype));

		pGeometry->Save(pStream);
	}
	
	string next_token(const char*& ch)
	{
		vector<char> token;
		while (*ch && (*ch == ',' || *ch == ')' || *ch == '(' || *ch == ' '))
		{
			ch++;
		}
		while(*ch && *ch != ',' && *ch != ')' && *ch != '(' && *ch != ' ')
		{
			token.push_back(*ch);
			ch++;
		}
		// while (*ch && (*ch==' '))
		// {
		// 	ch++;
		// }
		token.push_back('\0');
		return token.data();
	}
	string trim(const string& s)
	{
		s.substr(s.find_first_not_of(" \t\n"));	
		return s.substr(0, s.find_last_not_of(" \t\n") + 1);
	}

	//下面请实现解析wkt格式
	GGeometry* GGeometry::CreateFromWKT(const char* wkt)
	{
		string wkts = trim(wkt);
		wkt = wkts.data();
		string type = next_token(wkt);
		if(type == "POINT")
		{ 
			wkt++;
			double x = atof(next_token(wkt).c_str());
			double y = atof(next_token(wkt).c_str());
			return GPoint::Create(x,y);
		}
		else if(type == "LINESTRING")
		{
			vector<GCoordinate> coordinates;
			while(*wkt!=')')
			{
				wkt++;
				double x = atof(next_token(wkt).c_str());
				double y = atof(next_token(wkt).c_str());
				coordinates.push_back(GCoordinate(x,y));
			}
			return GLineString::Create(coordinates);
		}
		else if(type == "POLYGON")
		{	
			vector<GCoordinate> coordinates;
			vector<GLinearRing*> linearRings;
			GPolygon* polygon=NULL;
			while(*wkt!=')'&& *wkt)
			{
				wkt++;
				while(*wkt!=')'&& *wkt)
				{
					wkt++;
					double x = atof(next_token(wkt).c_str());
					double y = atof(next_token(wkt).c_str());
					coordinates.push_back(GCoordinate(x,y));
				}
				wkt++;
				if(polygon==NULL)
					polygon = GPolygon::Create(coordinates);
				else
				{
					auto lr = GLinearRing::Create(coordinates);
					polygon->AddInternalRing(lr,false);
					lr->Release();
				}
				coordinates.clear();
			}
			return polygon;
		}
		else if(type == "MULTIPOINT")
		{
			GMultiGeometry* multi = GMultiGeometry::Create(GGeometry::GT_POINT);
			while(*wkt!=')'&& *wkt)
			{
				wkt++;
				double x = atof(next_token(wkt).c_str());
				double y = atof(next_token(wkt).c_str());
				GPoint* point = GPoint::Create(x,y);
				multi->AppendGeometry(point,false);
				point->Release();
			}
			return multi;
		}
		else if(type == "MULTILINESTRING")
		{
			GMultiGeometry* multi = GMultiGeometry::Create(GGeometry::GT_LINE_STRING);
			while(*wkt!=')'&& *wkt)
			{ 
				wkt++;
				vector<GCoordinate> coordinates;
				while(*wkt!=')'&& *wkt)
				{
					wkt++;
					double x = atof(next_token(wkt).c_str());
					double y = atof(next_token(wkt).c_str());
					coordinates.push_back(GCoordinate(x,y));
				}
				wkt++;
				GLineString* lineString = GLineString::Create(coordinates);
				multi->AppendGeometry(lineString,false);
				lineString->Release();
				coordinates.clear();
			}
			return multi;
		}
		else if(type == "MULTIPOLYGON")
		{
			GMultiGeometry* multi = GMultiGeometry::Create(GGeometry::GT_POLYGON);
			while(*wkt!=')'&& *wkt)
			{
				wkt++;
				GPolygon* polygon = NULL;
				while(*wkt!=')'&& *wkt)
				{
					wkt++;
					vector<GCoordinate> coordinates;
					while(*wkt!=')'&& *wkt)
					{
						wkt++;
						double x = atof(next_token(wkt).c_str());
						double y = atof(next_token(wkt).c_str());
						coordinates.push_back(GCoordinate(x,y));
					}
					wkt++;
					if(polygon==NULL)
					{
						polygon = GPolygon::Create(coordinates);
					}
					else
					{
						auto lr = GLinearRing::Create(coordinates);
						polygon->AddInternalRing(lr,false);
						lr->Release();
					}
					coordinates.clear();	
				}
				wkt++;
				multi->AppendGeometry(polygon,false);
				polygon->Release();
			}	
			return multi;
		}
		return NULL;
	}

}