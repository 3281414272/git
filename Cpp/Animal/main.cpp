#include "Dog.h"
#include "Owner.h"
#include <iostream>
#include <vector>
using namespace std;

// 验证构造与析构顺序
void testConstructorDestructorOrder() {
    cout << "\n===== 构造与析构顺序测试 =====" << endl;
    Dog testDog("测试狗", 2, "萨摩耶");
    cout << "--- 局部对象即将析构 ---" << endl;
}

// 验证组合与继承的混合构造顺序
void testCompositionInheritance() {
    cout << "\n===== 组合+继承构造顺序测试 =====" << endl;
    Owner testOwner("测试主人", "组合狗", 1, "边牧");
    cout << "--- 组合对象即将析构 ---" << endl;
}

//  赋值兼容性测试
void testAssignmentCompatibility() {
    cout << "\n===== 赋值兼容性测试 =====" << endl;

    // 派生类对象可以赋值给基类对象
    Dog dog1("狗狗1", 3, "金毛");
    Animal animal1 = dog1;  // 对象切片
    cout << "基类对象（切片后）：" << animal1.name << endl;

    // 基类指针指向派生类对象
    Animal* animalPtr = new Dog("指针狗", 2, "哈士奇");
    animalPtr->eat("狗粮");  // 静态绑定
    animalPtr->speak();     // 动态绑定（多态）
    delete animalPtr;

    // 基类引用绑定派生类对象
    Dog dog2("引用狗", 4, "柯基");
    Animal& animalRef = dog2;
    animalRef.eat("零食");
    animalRef.speak();      // 多态调用
}

// 派生类访问限制测试
void testAccessRestrictions() {
    cout << "\n===== 派生类访问限制测试 =====" << endl;
    Dog testDog("访问测试狗", 1, "泰迪");
    testDog.testBaseAccess();

    // 测试公有成员访问
    cout << "外部访问公有成员：" << testDog.name << "，" << testDog.age << "岁" << endl;

    // 以下代码会编译错误
    // cout << testDog.habitat << endl;     // 错误：protected成员
    // cout << testDog.bloodType << endl;   // 错误：private成员
}

// 对象创建和析构测试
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
    assigned = original;            // 赋值操作
}

int main() {
    testConstructorDestructorOrder();
    testCompositionInheritance();
    testAssignmentCompatibility();
    testAccessRestrictions();
    testObjectCreationDestruction();

    cout << "\n===== 主函数中的对象测试 =====" << endl;
    Dog wangCai("旺财", 3, "金毛");
    wangCai.eat("骨头");
    wangCai.bark();
    wangCai.testBaseAccess();

    Owner zhangSan("张三", "小白", 2, "哈士奇");
    zhangSan.walkDog();

    Animal* animalPtr = new Dog("小黑", 1, "中华田园犬");
    animalPtr->eat("饭");
    animalPtr->speak();  // 多态调用
    delete animalPtr;

    cout << "\n程序结束，即将析构所有对象" << endl;
    return 0;
}