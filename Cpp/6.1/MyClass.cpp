#include "MyClass.h"
#include <iostream>

int MyClass::count = 0;

MyClass::MyClass(int n) : num(n) {
    count++; 
}

MyClass::~MyClass() {
    count--; 
}

void MyClass::setNum(int n) {
    num = n;
}

int MyClass::getNum() const {
    return num;
}
int MyClass::getCount() {
    return count;
}



void MyClass::printInfo() {
    std::cout << count << std::endl;
}