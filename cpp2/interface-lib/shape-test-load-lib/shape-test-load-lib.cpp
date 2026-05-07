// shape-test-load-lib.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#include <Windows.h>
#include <iostream>
#include "shaping.h"
using namespace shaping;

//!定义函数指针
typedef Geometry* (*fnCreateGeometry)(Geometry::eType type,const char* argv);

int main()
{
    std::cout << "load library demo\n";
	//加载DLL
	HMODULE hModule = LoadLibraryA("shaping.dll");
	_ASSERT(hModule);
	fnCreateGeometry theCreateGeometry = (fnCreateGeometry)GetProcAddress(hModule,"createGeometry");
	_ASSERT(theCreateGeometry);

	shaping::Geometry* geoms[4];
	geoms[0] = theCreateGeometry(Geometry::POINT, "1,2");//调用函数
	geoms[1] = theCreateGeometry(Geometry::LINE,"3,4,5,6");
	geoms[2] = theCreateGeometry(Geometry::RECT,"7,8,9,10");
	geoms[3] = theCreateGeometry(Geometry::CIRCLE,"11,12,13");

	for (int i = 0; i < 4; i++)
	{
		auto geom = geoms[i];
		std::cout << "<" << i << ">"
			<< geom->toString()
			<< " length:" << geom->length()
			<< " area:" << geom->area()
			<< std::endl;
	}
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
