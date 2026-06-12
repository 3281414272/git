#include "Dog.h"
#include "Cat.h"
#include "Owner.h"
#include <iostream>
#include <vector>
using namespace std;

// 自由函数：测试三种传递方式
void testValuePass(Animal animal) {  // 值传递（对象切片）
    cout << "\n--- 值传递测试 ---" << endl;
    animal.speak();
    animal.move();
}

void testPointerPass(Animal* animal) {  // 地址传递（多态有效）
    cout << "\n--- 地址传递测试 ---" << endl;
    animal->speak();
    animal->move();
}

void testReferencePass(Animal& animal) {  // 引用传递（多态有效）
    cout << "\n--- 引用传递测试 ---" << endl;
    animal.speak();
    animal.move();
}

// 多态特性测试
void testPolymorphism() {
    cout << "\n===== 多态特性测试 =====" << endl;

    Animal animal("通用动物", 5);
    Dog dog("大黄", 3, "中华田园犬");
    Cat cat("小花", 2, "白");

    // 测试三种传递方式
    cout << "\n【测试动物对象】" << endl;
    testValuePass(animal);
    testPointerPass(&animal);
    testReferencePass(animal);

    cout << "\n【测试狗对象】" << endl;
    testValuePass(dog);       // 值传递会切片，调用基类方法
    testPointerPass(&dog);    // 地址传递，多态有效
    testReferencePass(dog);   // 引用传递，多态有效

    cout << "\n【测试猫对象】" << endl;
    testValuePass(cat);       // 值传递会切片
    testPointerPass(&cat);    // 地址传递，多态有效
    testReferencePass(cat);   // 引用传递，多态有效
}

// 析构函数多态测试
void testDestructor() {
    cout << "\n===== 析构函数测试 =====" << endl;

    // 基类指针指向派生类对象（虚析构生效）
    cout << "\n【使用虚析构】" << endl;
    Animal* animal1 = new Dog("虚析构测试狗", 2, "萨摩耶");
    delete animal1;  // 先调用Dog析构，再调用Animal析构

    Animal* animal2 = new Cat("虚析构测试猫", 1, "黑");
    delete animal2;  // 先调用Cat析构，再调用Animal析构
}

// 原有测试函数保留
void testConstructorDestructorOrder() {
    cout << "\n===== 构造与析构顺序测试 =====" << endl;
    Dog testDog("测试狗", 2, "萨摩耶");
    cout << "--- 局部对象即将析构 ---" << endl;
}




void testObjectCreationDestruction() {
    cout << "\n===== 对象创建和析构测试 =====" << endl;

    cout << "\n--- 测试1：继承关系 ---" << endl;
    Dog* dogPtr = new Dog("堆上的狗", 2, "拉布拉多");
    dogPtr->bark();
    delete dogPtr;

    cout << "\n--- 测试2：组合关系 ---" << endl;
    Owner* ownerPtr = new Owner("堆上的主人", "组合狗", 3, "柴犬");
    ownerPtr->walkDog();
    delete ownerPtr;

    cout << "\n--- 测试3：对象数组 ---" << endl;
    Dog dogArray[2] = {Dog("数组狗1", 1, "品种1"), Dog("数组狗2", 2, "品种2")};

    cout << "\n--- 测试4：拷贝构造和赋值 ---" << endl;
    Dog original("原狗", 3, "原品种");
    Dog copyConstructed(original);  // 拷贝构造
    Dog assigned("被赋值狗", 1, "旧品种");
    assigned = original;
}

int main() {

    testObjectCreationDestruction();

    testPolymorphism();

    testConstructorDestructorOrder();

    testDestructor();

    return 0;
}