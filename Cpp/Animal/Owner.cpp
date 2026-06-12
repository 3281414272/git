#include "Owner.h"
#include <iostream>
using namespace std;

Owner::Owner(const string& oName, const string& dogName, int dogAge, const string& dogBreed)
    : ownerName(oName), pet(dogName, dogAge, dogBreed) {
    cout << "Owner 构造：" << ownerName << " 领养了 " << dogName << endl;
}

// 新增：使用现有Dog对象的构造函数
Owner::Owner(const string& oName, const Dog& existingDog)
    : ownerName(oName), pet(existingDog) {  // 调用Dog的拷贝构造函数
    cout << "Owner 构造：" << ownerName << " 领养了现有狗狗 " << existingDog.name << endl;
}

Owner::~Owner() {
    cout << "Owner 析构：" << ownerName << " 与 " << pet.name << " 分离" << endl;
}

void Owner::walkDog() const {
    cout << "\n组合测试 " << endl;
    cout << ownerName << " 带着 " << pet.name << " 散步" << endl;
    pet.bark();
    pet.eat("零食");
    cout << "---------------------\n" << endl;
}

void Owner::testComposition() const {
    cout << "\n组合关系测试：" << endl;
    cout << "主人 " << ownerName << " 的宠物信息：" << endl;
    cout << "名字：" << pet.name << "，年龄：" << pet.age << endl;
    pet.showBloodType();
}