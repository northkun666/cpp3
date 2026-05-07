#include "GPoint.h"
namespace gcore{
	//! 
 	GPoint::GPoint(f64 x,f64 y)
	{
		X = x;
		Y = y;
	}

	//! 
	GPoint::~GPoint(void)
	{


	}

	//!X
	f64 GPoint::GetX()
	{
		return X;
	}

	//!Y
	f64 GPoint::GetY()
	{
		return Y;
	}

	//!”Ă”œŚű±ê
	void GPoint::GetCoordinate(GCoordinate* pCoordinate)
	{
		if(pCoordinate)
		{
			pCoordinate->X = X;
			pCoordinate->Y = Y;
		}
	}

	//!ÉèÖĂ”ă
	void GPoint::SetCoordinate(f64 x,f64 y)
	{
		X = x;
		Y = y;
	}

	//!ÉèÖĂŚű±ê
	void GPoint::SetCoordinate(const GCoordinate& coordinate)
	{
		X = coordinate.X;
		Y = coordinate.Y;
	}

	//! 
	GBox2dd GPoint::GetBoundingBox()
	{
		return GBox2dd(X,Y,X,Y);
	}

	//!Clone
	GGeometry* GPoint::Clone()
	{
		return GPoint::Create(X,Y);
	}

	//! 
	GGeometry::EnumGeometryType GPoint::GetGeometryType()
	{
		return GGeometry::GT_POINT;
	}

	//---------------------------------------------------
	//!Save
	void GPoint::Save(IWriteFile* pStream)
	{
		pStream->Write(&X,sizeof(X));
		pStream->Write(&Y,sizeof(X));
	}

	//!Load
	void GPoint::Load(IReadFile* pStream)
	{
		pStream->Read(&X,sizeof(X),NULL);
		pStream->Read(&Y,sizeof(Y),NULL);
	}
	//---------------------------------------------------
	GPoint* GPoint::Create(f64 x,f64 y)
	{
		return new GPoint(x,y);
	}

	GPoint* GPoint::Create(const GCoordinate& coordinate)
	{
		return GPoint::Create(coordinate.X,coordinate.Y);
	}

	
	//! 
	void GPoint::Transform(ITransform* pTransformer)
	{
		if(pTransformer == NULL)return;
		pTransformer->Transform(X,Y,&X,&Y);
	}
}