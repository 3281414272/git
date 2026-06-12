#include "Animal.h"

// ---------------------- Animal 类实现 ----------------------
Animal::Animal(const std::string& n, int a) 
    : name(n), age(a), bloodType("温血") {
    std::cout << "Animal 构造：" << name << std::endl;
}

Animal::~Animal() {
    std::cout << "Animal 析构：" << name << std::endl;
}

void Animal::eat(const std::string& food) {
    std::cout << name << " 吃 " << food << std::endl;
}

void Animal::showBloodType() const {
    std::cout << name << " 的血型类型：" << bloodType << std::endl;
}

void Animal::sleep() const {
    std::cout << name << " 睡觉" << std::endl;
}

std::string Animal::getName() const {
    return name;
}

// ---------------------- Dog 类实现 ----------------------
Dog::Dog(const std::string& n, int a, const std::string& b) 
    : Animal(n, a), breed(b) {
    std::cout << "Dog 构造：" << name << "（品种：" << breed << "）" << std::endl;
}

Dog::~Dog() {
    std::cout << "Dog 析构：" << name << std::endl;
}

void Dog::eat(const std::string& food) {
    std::cout << name << "（" << breed << "）啃 " << food << std::endl;
}

void Dog::bark() const {
    std::cout << name << " 汪汪叫" << std::endl;
}

void Dog::testBaseAccess() const {
    std::cout << "基类保护成员 name：" << name << std::endl;
    showBloodType();
}

std::string Dog::getBreed() const {
    return breed;
}

// ---------------------- Owner 类实现 ----------------------
Owner::Owner(const std::string& on, const std::string& dn, int da, const std::string& db) 
    : ownerName(on), petDog(dn, da, db) {
    std::cout << "Owner 构造：" << ownerName << " 领养了 " << dn << std::endl;
}

Owner::~Owner() {
    std::cout << "Owner 析构：" << ownerName << " 与 " << petDog.getName() << " 分离" << std::endl;
}

void Owner::walkDog() const {
    std::cout << ownerName << " 遛 " << petDog.getName() << std::endl;
}

// ---------------------- 赋值兼容性测试函数实现 ----------------------
void testPtrCompatibility() {
    std::cout << "\n===== 测试1：基类指针指向派生类对象 =====" << std::endl;
    Animal* animalPtr1 = new Dog("旺财", 3, "金毛");
    animalPtr1->eat("骨头");
    animalPtr1->sleep();
    animalPtr1->showBloodType();
    delete animalPtr1;

    std::cout << "\n基类指针数组测试：" << std::endl;
    Animal* animalArray[2];
    animalArray[0] = new Dog("小白", 2, "哈士奇");
    animalArray[1] = new Dog("小黑", 1, "中华田园犬");
    for (int i = 0; i < 2; i++) {
        animalArray[i]->eat("狗粮");
        delete animalArray[i];
    }
}

void testRefCompatibility(Dog& dogRef) {
    std::cout << "\n===== 测试2：基类引用绑定派生类对象 =====" << std::endl;
    Animal& animalRef = dogRef;
    animalRef.eat("肉干");
    animalRef.sleep();
    animalRef.showBloodType();
}

void testObjectSlice() {
    std::cout << "\n===== 测试3：派生类对象赋值给基类对象（对象切片） =====" << std::endl;
    Dog dog1("大黄", 5, "藏獒");
    Animal animal1 = dog1;
    animal1.eat("馒头");
    animal1.sleep();
    std::cout << "注：对象切片后，派生类独有成员（如 breed）被丢弃" << std::endl;
}

void animalFunc(Animal animalParam) {
    std::cout << "\n值传递参数：";
    animalParam.eat("参数食物");
}

void animalPtrFunc(Animal* animalParam) {
    std::cout << "指针传递参数：";
    animalParam->eat("参数食物");
}

void animalRefFunc(Animal& animalParam) {
    std::cout << "引用传递参数：";
    animalParam.eat("参数食物");
}

void testParamCompatibility() {
    std::cout << "\n===== 测试4：函数参数的赋值兼容性 =====" << std::endl;
    Dog dog2("来福", 4, "贵宾犬");
    animalFunc(dog2);
    animalPtrFunc(&dog2);
    animalRefFunc(dog2);
}

void testDownCast() {
    std::cout << "\n===== 测试5：基类指针向下转型为派生类指针 =====" << std::endl;
    Animal* animalPtr2 = new Dog("豆豆", 2, "柯基");
    Dog* dogPtr = dynamic_cast<Dog*>(animalPtr2);
    if (dogPtr != nullptr) {
        dogPtr->eat("柯基专用粮");
        dogPtr->bark();
    }
    delete animalPtr2;
}