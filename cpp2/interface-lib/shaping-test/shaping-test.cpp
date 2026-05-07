// shaping-test.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "shaping.h"

int main()
{
    std::cout << "test for shaping dll lib\n";

	shaping::Geometry* geoms[4];
	geoms[0] = shaping::Point::create(1,2);
	geoms[1] = shaping::Line::create(3, 4, 5, 6);
	geoms[2] = shaping::Rect::create(7, 8, 9, 10);
	geoms[3] = shaping::Circle::create(11, 12,13);

	for (int i = 0; i < 4; i++)
	{
		auto geom = geoms[i];
		std::cout <<"<"<<i<<">"
				  << geom->toString() 
				  << " length:"<< geom->length()
				  <<" area:"<<geom->area()
				  <<std::endl;
	}
}
