#ifndef __C_LINE_STRING_H__
#define __C_LINE_STRING_H__
#include "GGeometry.h"

namespace gcore{

	class gcore_geom_api GLineString :public GGeometry
	{
	protected:
		GLineString(u32 count,GCoordinate* pCoordinates);

		GLineString(const vector<GCoordinate>& coordinates);
	public:

		~GLineString(void);

		//!µÃµ½°üÎ§ºÐ
		virtual	GBox2dd GetBoundingBox();

		//!Clone
		virtual GGeometry* Clone();

		//!µÃµ½¼¸ºÎÀàÐÍ
		virtual GGeometry::EnumGeometryType GetGeometryType();

		//!µÃµ½µãµÄ¸öÊý
		u32 GetCoordinateCount();

		//!µÃµ½×ø±ê
		void GetCoordinateAt(u32 index,GCoordinate* pCoordinate);
		
		const GCoordinate& GetCoordinateAt(u32 index);

		//!µÃµ½×ø±ê
		void GetCoordinates(GCoordinate* pCoordinates);
		
		//!µÃµ½×ø±ê
		void SetCoordinates(u32 count,GCoordinate* pCoordinates);

		//!ÉèÖÃ×ø±ê
		void SetCoordinate(u32 index,f64 x,f64 y);

		//!ÉèÖÃ×ø±ê
		void SetCoordinate(u32 index,const GCoordinate& coordinate);

		//!Çå³ý×ø±ê
		void Clear();

		//!²åÈë×ø±ê
		void InsertCoordinate(u32 index,const GCoordinate& coordinate);
		
		//!²åÈë×ø±ê
		void InsertCoordinate(u32 index,f64 x,f64 y);

		//!²åÈë×ø±ê
		void AppendCoordinate(const GCoordinate& coordinate);
		
		//!²åÈë×ø±ê
		void AppendCoordinate(f64 x,f64 y);

		//!ÒÆ³ý×ø±ê
		void RemoveCoordinate(u32 index);

		//!Save
		virtual void Save(IWriteFile* pStream);

		//!Load
		virtual void Load(IReadFile* pStream);


		//!¶Ô¼¸ºÎ¶ÔÏó½øÐÐ×ø±ê±ä»»
		void Transform(ITransform* pTransformer);

	public:
		
		static GLineString* Create();

		static GLineString* Create(u32 count,GCoordinate* pCoordinates);

		static GLineString* Create(const vector<GCoordinate>& pCoordinates);

		static GLineString* Create(f64 x1,f64 y1,f64 x2,f64 y2);

		static GLineString* Create(const GCoordinate& p0,const GCoordinate& p1);

	protected:
		vector<GCoordinate> Coordinates;	
		bool				Dirty;
		GBox2dd		BoundingBox;
	};

}


#endif
