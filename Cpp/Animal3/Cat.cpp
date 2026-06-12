#include "Cat.h"
#include <iostream>
using namespace std;

Cat::Cat(const string& n, int a, const string& color)
    : Animal(n, a), furColor(color) {
    habitat = "家";
    cout << "Cat 构造：" << name << "（" << furColor << "色猫）" << endl;
}