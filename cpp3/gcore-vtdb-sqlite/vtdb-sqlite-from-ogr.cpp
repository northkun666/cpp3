#include "ogrsf_frmts.h"
#include "gcore-vtdb-sqlite.h"
#include "GVectorDataLayer.h"
#include "GLineString.h"
#include "GGeometry.h"
#include <iostream>
#include <string>
#include <cstring>

using namespace gcore;

//将ogr的图层，导入到gcore-vtdb-sqlite中
//参数形式为 -o sqlitedb路径 -i shapefile路径 -n 图层名称
int main(int argc,char **argv)
{
    std::string outputDb;
    std::string inputShp;
    std::string layerName;

    // 解析命令行参数
    for (int i = 1; i < argc; i += 2) {
        if (i + 1 >= argc) {
            std::cerr << "参数不完整" << std::endl;
            return 1;
        }
        if (strcmp(argv[i], "-o") == 0) {
            outputDb = argv[i + 1];
        } else if (strcmp(argv[i], "-i") == 0) {
            inputShp = argv[i + 1];
        } else if (strcmp(argv[i], "-n") == 0) {
            layerName = argv[i + 1];
        } else {
            std::cerr << "未知参数: " << argv[i] << std::endl;
            return 1;
        }
    }

    if (outputDb.empty() || inputShp.empty() || layerName.empty()) {
        std::cerr << "用法: " << argv[0] << " -o sqlitedb路径 -i shapefile路径 -n 图层名称" << std::endl;
        return 1;
    }

    // 注册OGR驱动
    GDALAllRegister();

    // 打开输入数据源
    GDALDataset* poDS = (GDALDataset*)GDALOpenEx(inputShp.c_str(), GDAL_OF_VECTOR | GDAL_OF_READONLY, NULL, NULL, NULL);
    if (poDS == NULL) {
        std::cerr << "无法打开输入文件: " << inputShp << std::endl;
        return 1;
    }

    // 获取输入图层
    OGRLayer* poLayer = poDS->GetLayer(0);


    if (poLayer == NULL) {
        std::cerr << "无法获取图层" << std::endl;
        GDALClose(poDS);
        return 1;
    }

    // 创建输出数据源
    GVectorDataSource* pOutputDS = CreateVectorDataSourceSQLite(outputDb.c_str());
    if (pOutputDS == NULL) {
        std::cerr << "无法创建输出数据库: " << outputDb << std::endl;
        GDALClose(poDS);
        return 1;
    }

    // 创建输出图层
    OGRFeatureDefn* poFDefn = poLayer->GetLayerDefn();
    GVectorDataLayerDefn* pLayerDefn = GVectorDataLayerDefn::Create(GVectorDataLayer::VLT_GEOMETRY_COLLECTION);

    // 复制字段定义
    for (int iField = 0; iField < poFDefn->GetFieldCount(); iField++) {
        OGRFieldDefn* poFieldDefn = poFDefn->GetFieldDefn(iField);
        GFieldDefn::EnumFieldType fieldType;
        switch (poFieldDefn->GetType()) {
            case OFTInteger:
                fieldType = GFieldDefn::ftInteger;
                break;
            case OFTReal:
                fieldType = GFieldDefn::ftReal;
                break;
            case OFTString:
                fieldType = GFieldDefn::ftText;
                break;
            default:
                fieldType = GFieldDefn::ftText;
                break;
        }
        pLayerDefn->AddField(poFieldDefn->GetNameRef(), fieldType, poFieldDefn->GetWidth());
    }

    GVectorDataLayer* pOutputLayer = pOutputDS->CreateLayer(layerName, pLayerDefn);
    if (pOutputLayer == NULL) {
        std::cerr << "无法创建输出图层" << std::endl;
        delete pOutputDS;
        GDALClose(poDS);
        return 1;
    }

    auto srf = poLayer->GetSpatialRef();
    if(srf != NULL)
    {
        char* srs;
        srf->exportToWkt(&srs);
        pOutputLayer->setCRSDefn(srs);
        CPLFree(srs);
    }

    cout<<"开始导入..."<<layerName<<endl;
    // 遍历要素并导入
    OGRFeature* poFeature;
    poLayer->ResetReading();
    GVectorDataInsert* pCmd = pOutputLayer->CreateInsertCommand();
    int i=0;
    while ((poFeature = poLayer->GetNextFeature()) != NULL) {
        // 创建新要素

        // 设置几何
        OGRGeometry* poGeom = poFeature->GetGeometryRef();
        if (poGeom != NULL) {
            char* wkt;
            poGeom->exportToWkt(&wkt);
            GGeometry* pGeom = GGeometry::CreateFromWKT(wkt);
            if (pGeom != NULL) {
                pCmd->SetGeometry(pGeom);
                pGeom->Release();
            }
            CPLFree(wkt);
        }

        // 设置属性
        for (int iField = 0; iField < poFDefn->GetFieldCount(); iField++) {
            OGRFieldDefn* poFieldDefn = poFDefn->GetFieldDefn(iField);
            fvariant_t val;
            switch (poFieldDefn->GetType()) {
                case OFTInteger:
                    val = poFeature->GetFieldAsInteger(iField);
                    break;
                case OFTReal:
                    val = poFeature->GetFieldAsDouble(iField);
                    break;
                case OFTString:
                    val = std::string(poFeature->GetFieldAsString(iField));
                    break;
                default:
                    val = std::string(poFeature->GetFieldAsString(iField));
                    break;
            }
            pCmd->SetFieldValue(iField, val);
        }
        // 执行插入
        pCmd->Execute();
        if(i%100==0)
        {
            cout<<i<<"...";
            cout.flush();
        }
        i++;
        OGRFeature::DestroyFeature(poFeature);
        
    }
    pCmd->Release();
    pOutputLayer->UpdateSpatialIndex();
    // 清理
    delete pOutputLayer;
    delete pOutputDS;
    GDALClose(poDS);

    std::cout << "导入完成" << std::endl;
    return 0;
}


