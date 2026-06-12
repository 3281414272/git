#ifndef ANIMAL_H
#define ANIMAL_H

#include <iostream>
#include <string>

// 基类 Animal 声明
class Animal {
protected:
    std::string name;
    int age;
    std::string bloodType; // 私有属性（仅基类成员函数可访问）
public:
    // 构造函数声明
    Animal(const std::string& n, int a);
    // 虚析构函数声明
    virtual ~Animal();
    // 虚函数声明
    virtual void eat(const std::string& food);
    // 公有方法声明
    void showBloodType() const;
    void sleep() const;
    // 获取name的方法（供Owner类访问）
    std::string getName() const;
};

// 派生类 Dog 声明（公有继承 Animal）
class Dog : public Animal {
private:
    std::string breed; // 品种
public:
    // 构造函数声明
    Dog(const std::string& n, int a, const std::string& b);
    // 析构函数声明
    ~Dog() override;
    // 重写虚函数声明
    void eat(const std::string& food) override;
    // 派生类独有成员函数声明
    void bark() const;
    // 测试访问基类成员的函数声明
    void testBaseAccess() const;
    // 获取品种的方法
    std::string getBreed() const;
};

// 辅助类 Owner 声明（组合 Dog 对象）
class Owner {
private:
    std::string ownerName;
    Dog petDog; // 组合成员：Dog 对象
public:
    // 构造函数声明
    Owner(const std::string& on, const std::string& dn, int da, const std::string& db);
    // 析构函数声明
    ~Owner();
    // 成员函数声明
    void walkDog() const;
};

// 赋值兼容性测试函数声明
void testPtrCompatibility();
void testRefCompatibility(Dog& dogRef);
void testObjectSlice();
void animalFunc(Animal animalParam);
void animalPtrFunc(Animal* animalParam);
void animalRefFunc(Animal& animalParam);
void testParamCompatibility();
void testDownCast();

#endif // ANIMAL_H