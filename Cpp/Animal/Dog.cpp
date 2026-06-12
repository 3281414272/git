#include "Dog.h"
#include <iostream>
using namespace std;

// 主要构造函数
Dog::Dog(const string& n, int a, const string& br)
    : Animal(n, a), breed(br) {
    habitat = "家";
    cout << "Dog 构造：" << name << "（品种：" << breed << "）" << endl;
}

// 新增：重载构造函数
Dog::Dog(const string& n, int a)
    : Animal(n, a), breed("未知品种") {
    habitat = "家";
    cout << "Dog 构造：" << name << "（品种：" << breed << "）" << endl;
}

// 新增：拷贝构造函数
Dog::Dog(const Dog& other)
    : Animal(other), breed(other.breed + "(副本)") {
    cout << "Dog 拷贝构造：" << name << "（品种：" << breed << "）" << endl;
}

// 新增：赋值运算符重载
Dog& Dog::operator=(const Dog& other) {
    if (this != &other) {
        Animal::operator=(other);  // 调用基类赋值操作
        breed = other.breed + "(赋值)";
        cout << "Dog 赋值操作：" << name << "（品种：" << breed << "）" << endl;
    }
    return *this;
}

Dog::~Dog() {
    cout << "Dog 析构：" << name << endl;
}

void Dog::bark() const {
    cout << name << " 汪汪！" << endl;
}

void Dog::testBaseAccess() const {
    cout << "\n派生类访问基类成员测试 " << endl;
    cout << "公有成员访问：" << name << "，" << age << "岁" << endl;
    cout << "保护成员访问：栖息地=" << habitat << endl;
    showBloodType();
    cout << "---------------------\n" << endl;
}