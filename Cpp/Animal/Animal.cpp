#include "Animal.h"
#include <iostream>
using namespace std;

Animal::Animal(const string& n, int a) : name(n), age(a), bloodType("未知血型"), habitat("未知栖息地") {
    cout << "Animal 默认构造：" << name << "，年龄：" << age << endl;
}

Animal::Animal(const Animal& other)
    : name(other.name + "(副本)"), age(other.age), bloodType(other.bloodType), habitat(other.habitat) {
    cout << "Animal 拷贝构造：" << name << endl;
}

Animal& Animal::operator=(const Animal& other) {
    if (this != &other) {
        name = other.name + "(赋值)";
        age = other.age;
        bloodType = other.bloodType;
        habitat = other.habitat;
        cout << "Animal 赋值操作：" << name << endl;
    }
    return *this;
}

Animal::~Animal() {
    cout << "Animal 析构：" << name << endl;
}

void Animal::eat(const string& food) const {
    cout << name << "（" << age << "岁）吃" << food << endl;
}

void Animal::showBloodType() const {
    cout << name << " 血型：" << bloodType << endl;
}