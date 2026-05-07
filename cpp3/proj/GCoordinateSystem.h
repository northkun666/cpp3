#ifndef __G_COORDINATE_SYSTEM_H__
#define __G_COORDINATE_SYSTEM_H__

#include "GCoreBase.h"
#include "GGeometry.h"


namespace gcore
{
	//!坐标系统定义
	class gcoreCORE_API GCoordinateSystem :public GUnknown
	{
	public:
		enum CoordinateSystemType
		{
			CST_UNKNOWN,	//未知的坐标系统
			CST_LONLAT,		//经纬度坐标系统
			CST_PROJECTION,	//投影坐标系统
			CST_GEOCENTER   //地心坐标系统
		};
	public:
		//!构造函数
		GCoordinateSystem(const string& wkName);

		virtual ~GCoordinateSystem();

		//!获取名字
		const string&	GetName();
		
		//!获取坐标系统类型
		virtual CoordinateSystemType GetType();

		//!获取参数
		const string& GetParameters();

		//!获取WkName
		const string& GetWkName();
		//!
		bool Forward(double lon, double lat, double* x, double* y) { *x = lon; *y = lat; return true; }
		//!
		bool Inverse(double x, double y, double* lon, double* lat) { *lon = x; *lat = y; return true; }

		static GCoordinateSystem*	CreateUnknownCoordinateSystem();

		static void					LoadEPSG();

		static void					FreeEPSG();

		static int					GetEPSGCoordSysCount();

		static GCoordinateSystem*	GetEPSGCoordinateSystem(int index);

		static GCoordinateSystem*	GetEPSGCoordinateSystem(const string& name);

		static ITransform*		    CreateTransform(GCoordinateSystem* pInCS, GCoordinateSystem* pOutCS);
	protected:
		string							mWkName;
		string							mName;
		string							mParameters;
		static vector<GCoordinateSystem*> EPSGList;
	};

	class GCoordinateSystemPROJ :public GCoordinateSystem
	{
	public:
		GCoordinateSystemPROJ(const string& name, const string& wkName, const string& projs, void* proj);
		~GCoordinateSystemPROJ();

		//!得到坐标变化类型
		virtual CoordinateSystemType GetType();
		//!
		bool Forward(double lon, double lat, double* x, double* y);
		//!
		bool Inverse(double x, double y, double* lon, double* lat);
	protected:
		void*			mPROJ;
		friend class	GTransformPROJ;
	};


	class GTransformNull :public ITransform
	{
	public:
		virtual void Transform(double inX, double inY, double* outX, double* outY)
		{
			*outX = inX;
			*outY = inY;
		}
	};

	class GTransformPROJ :public ITransform
	{
	public:
		GTransformPROJ(GCoordinateSystemPROJ* inCS, GCoordinateSystemPROJ* outCS);
		~GTransformPROJ();
		virtual void Transform(double inX, double inY, double* outX, double* outY);
	private:
		GCoordinateSystemPROJ* mInPROJ;
		GCoordinateSystemPROJ* mOutPROJ;
		void* mPJTransform;
		void* mPJTransformNormal;
	};

}

#endif