#ifndef OWNER_H
#define OWNER_H

#include "Dog.h"
#include <string>
using namespace std;

class Owner {
private:
    string ownerName;
    Dog pet;  // 组合关系：Owner包含Dog对象

public:
    // 构造函数重载
    Owner(const string& oName, const string& dogName, int dogAge, const string& dogBreed);
    Owner(const string& oName, const Dog& existingDog);

    ~Owner();

    void walkDog() const;
    void testComposition() const;
};

#endif  // OWNER_H