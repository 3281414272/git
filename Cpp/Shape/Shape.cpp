#include "Shape.h"
#include <iostream>
#include <cmath>

// 静态成员定义
int Shape::nextId = 1;

// Shape类成员函数实现
Shape::Shape() : name("Unknown"), id(generateId()) {
    std::cout << "Shape constructor called for " << name << " (ID: " << id << ")\n";
}

Shape::Shape(const std::string& name, int id) : name(name), id(id) {
    std::cout << "Shape parameterized constructor called for " << name << " (ID: " << id << ")\n";
}

Shape::~Shape() {
    std::cout << "Shape destructor called for " << name << " (ID: " << id << ")\n";
}

double Shape::area() const {
    return 0.0;  // 基类返回0，应由派生类重写
}

double Shape::perimeter() const {
    return 0.0;  // 基类返回0，应由派生类重写
}

void Shape::display() const {
    std::cout << "Shape: " << name << ", ID: " << id << std::endl;
}

std::string Shape::getName() const {
    return name;
}

int Shape::getId() const {
    return id;
}

void Shape::setName(const std::string& name) {
    this->name = name;
}

void Shape::setId(int id) {
    this->id = id;
}

int Shape::generateId() {
    return nextId++;
}

// Circle类成员函数实现
Circle::Circle() : Shape("Circle", generateId()), radius(1.0) {
    std::cout << "Circle default constructor called\n";
}

Circle::Circle(double radius, const std::string& name)
    : Shape(name, generateId()), radius(radius) {
    std::cout << "Circle parameterized constructor called with radius: " << radius << std::endl;
}

Circle::~Circle() {
    std::cout << "Circle destructor called for " << name << std::endl;
}

double Circle::area() const {
    return M_PI * radius * radius;
}

double Circle::perimeter() const {
    return 2 * M_PI * radius;
}

void Circle::display() const {
    // 可以访问基类的protected成员name和id
    std::cout << "Circle - Name: " << name << ", ID: " << id
              << ", Radius: " << radius
              << ", Area: " << area()
              << ", Perimeter: " << perimeter() << std::endl;
}

double Circle::getRadius() const {
    return radius;
}

void Circle::setRadius(double radius) {
    this->radius = radius;
}

void Circle::demonstrateProtectedAccess() {
    std::cout << "=== Demonstrating Protected Member Access ===" << std::endl;
    std::cout << "Accessing protected member 'name' directly: " << name << std::endl;
    std::cout << "Accessing protected member 'id' directly: " << id << std::endl;

    // 可以通过公共接口访问（但直接访问protected成员也是允许的）
    std::cout << "Accessing via public getter - Name: " << getName() << std::endl;
    std::cout << "Accessing via public getter - ID: " << getId() << std::endl;

    // 修改protected成员
    std::string oldName = name;
    name = "Modified " + name;
    std::cout << "Modified name from '" << oldName << "' to '" << name << "'" << std::endl;

    // 恢复原名
    name = oldName;
}

// 这个函数如果取消注释会导致编译错误
/*
void Circle::tryAccessPrivate() {
    // 错误：不能访问基类的private成员
    // std::cout << "Trying to access private member: " << nextId << std::endl;
    // std::cout << "Trying to call private function: " << generateId() << std::endl;
}
*/