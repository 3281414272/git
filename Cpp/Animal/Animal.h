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

    virtual ~Animal();
    void eat(const string& food) const;
    void showBloodType() const;

    virtual void speak() const {
        cout << name << " 发出动物叫声" << endl;
    }
};

#endif  // ANIMAL_H