#include "gcore-vtdb-sqlite.h"
#include "GVectorDataLayer.h"
#include "GLineString.h"
#include <iostream>

using namespace gcore;

GLineString* make_circle(double radius,double x,double y)
{
    GLineString* line = GLineString::Create();
    for(double i=0;i<360;i+=10)
    {
        double x1 = x + radius * cos(i);
        double y1 = y + radius * sin(i);
        line->AppendCoordinate(x1,y1);
    }
    return line;
}

int main(int argc, char* argv[])
{
    auto vtdb = CreateVectorDataSourceSQLite("./test.db","test.db");
    auto pLayer = vtdb->GetLayer("test");
    if(pLayer == nullptr)
    {
        auto LayerDefn =  GVectorDataLayerDefn::Create(GVectorDataLayer::VLT_LINE_STRING);

        LayerDefn->AddField("name",GFieldDefn::ftTextW,100);
        LayerDefn->AddField("size",GFieldDefn::ftInteger,10);

        pLayer = vtdb->CreateLayer("test",LayerDefn);

         auto insertOp = pLayer->CreateInsertCommand();

        for(int i=0;i<10;i++)
        {
            insertOp->SetFieldValue("name",fvariant_t(wstring(L"几何-")+std::to_wstring(i)));
            insertOp->SetFieldValue("size",fvariant_t(i));
            GLineString* line = make_circle(i,i,i);
            insertOp->SetGeometry(line);
            insertOp->Execute();
            line->Release();
        }
    }
    else
    {
        auto selectOp = pLayer->CreateQueryCommand(true);
        pLayer->setCRSDefn("EPSG:4326");
        selectOp->AddField("name");
        selectOp->AddField("size");
        auto result = selectOp->Execute();
        auto dump_field = [result](int ix)
        {
            auto type = result->GetFieldDef(ix);
            auto val = result->GetFieldValue(ix);
            std::cout<<type->GetName();
            if(type->GetFieldType()==GFieldDefn::ftTextW)
            {
                std::wcout<<"---\t"<<std::get<wstring>(val)<<std::endl;
            }
            else if(type->GetFieldType()==GFieldDefn::ftText)
            {
                std::cout<<"---\t"<<std::get<string>(val)<<std::endl;
            }
            else if(type->GetFieldType()==GFieldDefn::ftInteger)
            {
                std::cout<<"---\t"<<std::get<int>(val)<<std::endl;
            }
            else if(type->GetFieldType()==GFieldDefn::ftReal)
            {
                std::cout<<"---\t"<<std::get<double>(val)<<std::endl;
            }
        };
        while(result->MoveNext())
        {
            auto type = result->GetFieldDef(0);
            // string name = std::get<string>(result->GetFieldValue("name"));
            // int size = std::get<int>(result->GetFieldValue("size"));
            dump_field(0);
            dump_field(1);

            auto geometry = result->GetGeometry();
            if(geometry!=nullptr)
            {
                GLineString* line = dynamic_cast<GLineString*>(geometry);
                if(line!=nullptr)
                {
                    for(int i=0;i<line->GetCoordinateCount();i++)
                    {
                        auto coord = line->GetCoordinateAt(i);
                        std::cout<<"---\t"<<coord.X<<"\t"<<coord.Y<<std::endl;
                    }
                }
            }
        }
        result->Release();
    }

    vtdb->Close();
    vtdb->Release();
    //LayerDefn->Release();
}