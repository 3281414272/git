#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include <iostream>
using namespace std;

class Animal {
private:
    string bloodType;

protected:
    string habitat;

public:
    string name;
    int age;

    // 默认构造函数
    Animal(const string& n = "未知动物", int a = 0);
    // 拷贝构造函数
    Animal(const Animal& other);
    // 赋值运算符重载
    Animal& operator=(const Animal& other);

    // 虚析构函数（确保多态析构）
    virtual ~Animal();

    void eat(const string& food) const;
    void showBloodType() const;

    // 虚函数（多态基础）
    virtual void speak() const {
        cout << name << " 发出动物叫声" << endl;
    }
    virtual void move() const {
        cout << name << " 以未知动物的方式移动" << endl;
    }
    virtual void sleep() const {
        cout << name << " 以动物的方式睡觉" << endl;
    }
};

#endif  // ANIMAL_H