#ifndef DOG_H
#define DOG_H

#include "Animal.h"
#include <string>
using namespace std;

class Dog : public Animal {
private:
    string breed;

public:
    // 构造函数重载
    Dog(const string& n, int a, const string& br);
    Dog(const string& n, int a);  // 省略品种的构造函数
    Dog(const Dog& other);        // 拷贝构造函数

    // 赋值运算符重载
    Dog& operator=(const Dog& other);

    ~Dog();

    void bark() const;
    void testBaseAccess() const;

    //基类虚函数
    void speak() const override {
        cout << name << "（品种：" << breed << "）汪汪叫！" << endl;
    }
    void move() const override {
        cout << name << "（" << breed << "）跑步前进" << endl;
    }
    void sleep() const override {
        cout << name << "（" << breed << "）趴着睡觉" << endl;
    }
};

#endif  // DOG_H