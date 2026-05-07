#include <iostream>
#include "lib-math.h"
#include "lib-math-x.h"
int main() {
 int c = add(1,2);
 int d = sqr2(1,2);
 int e = sub(5, 2); 
 int f = mul(3, 4);
 printf("Hello World!-CMAKE add(1,2)=");
  std::cout << "Hello World!-CMAKE add2(1,2)="<<c<< std::endl;
  std::cout << "Hello World!-CMAKE sqr2(1,2)="<<d<< std::endl;
  std::cout << "Hello World!-CMAKE sub(5,2)="<< e << std::endl;
  std::cout << "Hello World!-CMAKE mul(3,4)="<< f << std::endl;
  std::cout.flush();
  return 0;
}