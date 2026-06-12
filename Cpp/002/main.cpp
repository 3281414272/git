#include<iostream>
#include "calc.h"
#include "calc.cpp"
using namespace std;
int main(){
    double a,b,c;
    cout << "请输入一元二次方程的系数 a, b, c";
    cin>>a>>b>>c;
    calc(a, b, c);
    return 0;
}