#include "MyClass.h"
#include <iostream>

int main() {
    //通过类名调用
    std::cout << "初始对象数量: " << MyClass::getCount() << std::endl;
    MyClass::printInfo();

    MyClass obj1(20);
    MyClass obj2(30);

    //通过对象调用
    std::cout << "创建两个对象后:" << std::endl;
    std::cout << "obj1调用计数: " << obj1.getCount() << std::endl;
    obj2.printInfo();

    // 访问普通成员
    std::cout << "obj1的数值: " << obj1.getNum() << std::endl;
    std::cout << "obj2的数值: " << obj2.getNum() << std::endl;

    {
        // 局部作用域内创建对象
        MyClass obj3(40);
        std::cout << "局部作用域内创建obj3后:" << std::endl;
        MyClass::printInfo();
    } // obj3在此处销毁

    // 验证对象销毁后静态计数变化
    std::cout << "局部作用域结束后:" << std::endl;
    MyClass::printInfo();

    return 0;
}