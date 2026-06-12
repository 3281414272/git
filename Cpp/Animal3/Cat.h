#ifndef CAT_H
#define CAT_H

#include "Animal.h"
#include <string>
using namespace std;

class Cat : public Animal {
private:
    string furColor;  // 猫的毛色

public:
    // 构造函数
    Cat(const string& n, int a, const string& color);

    // 重写基类虚函数
    void speak() const override {
        cout << name << "（" << furColor << "色猫）喵喵叫" << endl;
    }
    void move() const override {
        cout << name << "（" << furColor << "色猫）走" << endl;
    }
    void sleep() const override {
        cout << name << "（" << furColor << "色猫）睡觉" << endl;
    }

    // 猫特有方法
    void meow() const {
        cout << name << " 发出轻柔的喵喵声" << endl;
    }
};

#endif  // CAT_H