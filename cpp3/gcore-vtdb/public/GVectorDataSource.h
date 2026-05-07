#ifndef __G_VECTOR_DATA_SOURCE_H__
#define __G_VECTOR_DATA_SOURCE_H__


#include "GVectorDataExports.h"
#include "GUnknown.h"
#include "GGeometry.h"
#include "GVectorDataLayer.h"

namespace gcore{

	class GVectorDataLayer;
	class GFieldDefn;
	class GVectorDataLayerDefn;

	//!矢量数据源
	class gcore_vtdb_api GVectorDataSource:public GUnknown
	{
	public:
		enum EnumVectorDSType
		{
			VDT_UNKNOWN,
			VDT_SQLite
		};

		enum EnumVectorDSStatus
		{
			VDS_UNKNOWN,
			VDS_OPEN,
			VDS_CLOSED,
			VDS_ERROR
		};
	public:
		//!构造函数
		GVectorDataSource(const std::string& name);

		//!析构函数
		~GVectorDataSource(void);

		//!数据源名称
		virtual const std::string& GetName();

		//!是否打开状态
		virtual EnumVectorDSStatus	GetStatus();

		//!关闭数据源
		virtual bool	Close()=0;

		//!数据源的类型
		virtual EnumVectorDSType GetDSType()=0;

		//!得到得到矢量图层的个数
		virtual u32	GetVectorLayerCount()=0;

		//!得到图层
		virtual GVectorDataLayer* GetLayer(u32 index)=0;

		//!得到图层
		virtual GVectorDataLayer* GetLayer(const std::string& name)=0;
		
		//!创建图层
		virtual GVectorDataLayer* CreateLayer(const std::string& name,GVectorDataLayerDefn* pLayerDefn){return NULL;}

		//!删除Layer
		bool	DeleteLayer(const std::string& name){return false;}
	protected:
		std::string Name;
		EnumVectorDSStatus	Status;
	};

}

#endif