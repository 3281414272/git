#include <iostream>
#include "calc.h"
using namespace std;
int main(  ){
   int m = 3, n = 5;
   double a = 3.3, b=5.5;
   char str1[80] = "Tom", str2[80] = "Jerry";
   const char *p1 = "Tom", *p2 = "Jerry";
    Calc Calc; //创建 Calc 类的对象
    cout << "m = " << m << ", n = " << n << endl;
    Calc.swap(&m, &n); //调用模板函数交换两个值
    cout << "m = " << m << ", n = " << n << endl;
   cout << "a = " << a << ", b= " <<b << endl;
    Calc.swap(&a, &b); //调用模板函数交换两个值
    cout << "a = " << a << ", b= " <<b << endl;
   cout << str1 << '\t' << str2 << endl;
    Calc.swapstr(str1, str2); 
    cout << str1 << '\t' << str2 << endl;
    cout << p1 << '\t' << p2 << endl;
    Calc.swap(&p1, &p2); //调用模板函数交换两个值
    cout << p1 << '\t' << p2 << endl;
   return 0;
}