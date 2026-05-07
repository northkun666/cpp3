#include "gcore-vtdb-sqlite.h"
#include "sqlite3.h"
#include "GPolygon.h"
#include "FileUtils.h"
#include <iostream>
using namespace std;
using namespace gcore;

//字节流转化为base64
string bytes_to_base64(unsigned char* data,int size)
{
    static const char* base64_chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    string result;
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];
    while (size--) {
        char_array_3[i++] = *(data++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;
            for(i = 0; i < 4; i++)
                result += base64_chars[char_array_4[i]];
            i = 0;
        }
    }
    if (i) {
        for(j = i; j < 3; j++)
            char_array_3[j] = '\0';
        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;
        for (j = 0; (j < i + 1); j++)
            result += base64_chars[char_array_4[j]];
        while((i++ < 3))
            result += '=';
    }
    return result;
}
void dump_table(GVectorDataLayer* layer,f32 minx,f32 miny,f32 maxx,f32 maxy)
{   
    auto query = layer->CreateQueryCommand(true);

    if(minx!=maxx&&miny!=maxy)
    {
        auto filter  = GPolygon::Create(GBox2dd(minx,miny,maxx,maxy));
        query->SetSpatialFilter(GVectorDataQuery::SFT_BOUNDING_BOX,filter);
        filter->Release();
    }

    auto result = query->Execute();
    for(int i=0;i<result->GetFieldCount();i++)
    {
        auto field = result->GetFieldDef(i);
       std::cout<<field->GetName().c_str()<<"%s\t";
    }

    std::cout<<"\n-------------------------------"<<std::endl;


    while(result->MoveNext())
    {
        for(int i=0;i<result->GetFieldCount();i++)
        {
                auto field = result->GetFieldDef(i);
                auto val = result->GetFieldValue(i);
                if(val.index()==1)
                {
                    std::cout<<std::get<int>(val)<<"\t";
                }
                else if(val.index()==2)
                {
                    std::cout<<std::get<f64>(val)<<"\t";
                }
                else if(val.index()==3)
                {
                    std::cout<<std::get<std::string>(val)<<"\t";
                }
        }
        auto geom=result->GetGeometry();
        if(geom)
        {
            std::cout<<"geometry:"<<geom->GetGeometryType()<<" bbox(";
            auto bbox= geom->GetBoundingBox();
            std::cout<<bbox.MinEdge.X<<" ";
            std::cout<<bbox.MinEdge.Y<<" ";
            std::cout<<bbox.MaxEdge.X<<" ";
            std::cout<<bbox.MaxEdge.Y<<")";

            GMemoWriteFile memo("memo.bin");
            GGeometry::SaveToStream(geom,&memo);
            std::cout<<"data:"<<bytes_to_base64(memo.GetBuffer(),memo.GetDataSize()>10?10:memo.GetDataSize());
        }
        std::cout<<std::endl;
    }

    query->Release();

}

/*
    -db db_file -l layer_name -bbox minx miny maxx maxy 
    or no --box
*/
int main(int argc,char** argv)
{

    string db_file;
    string layer_name;
    double minx,miny,maxx,maxy;
    minx=miny=maxx=maxy=0;

    for(int i=1;i<argc;i++)
    {
        if(strcmp(argv[i],"-db")==0)
        {
            db_file = argv[i+1];
        }
        else if(strcmp(argv[i],"-l")==0)
        {
            layer_name = argv[i+1];
        }
        else if(strcmp(argv[i],"-bbox")==0)
        {
            minx = atof(argv[i+1]);
            miny = atof(argv[i+2]);
            maxx = atof(argv[i+3]);
            maxy = atof(argv[i+4]);
        } 
    }

    auto db = OpenVectorDataSourceSQLite(db_file.c_str(),"db");
    auto layer = db->GetLayer(layer_name);
    dump_table(layer,minx,miny,maxx,maxy);
    db->Close();
    db->Release();
}