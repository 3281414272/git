#include <iostream>
#include "Shape.h"

// 演示组合关系的类
class ShapeContainer {
private:
    Circle circle;  // 组合关系：ShapeContainer拥有Circle对象
    Shape* shapePtr;  // 指向基类的指针，演示多态

public:
    ShapeContainer(double radius, const std::string& name)
        : circle(radius, name), shapePtr(new Circle(radius * 2, name + " Large")) {
        std::cout << "ShapeContainer constructor called\n";
    }

    ~ShapeContainer() {
        delete shapePtr;
        std::cout << "ShapeContainer destructor called\n";
    }

    void demonstrateFeatures() {
        std::cout << "\n=== Demonstrating Inheritance Features ===" << std::endl;

        // 1. 演示对基类protected成员的访问
        circle.demonstrateProtectedAccess();

        std::cout << "\n=== Demonstrating Polymorphism ===" << std::endl;

        // 2. 通过基类指针调用派生类函数（多态）
        std::cout << "Via base class pointer:" << std::endl;
        shapePtr->display();
        std::cout << "Area: " << shapePtr->area() << std::endl;

        std::cout << "\n=== Demonstrating Object Slicing Prevention ===" << std::endl;

        // 3. 直接使用派生类对象
        std::cout << "Via derived class object:" << std::endl;
        circle.display();

        std::cout << "\n=== Demonstrating Public Interface ===" << std::endl;

        // 4. 演示公共接口的使用
        std::cout << "Circle name: " << circle.getName() << std::endl;
        std::cout << "Circle ID: " << circle.getId() << std::endl;
        std::cout << "Circle radius: " << circle.getRadius() << std::endl;

        // 5. 修改属性
        circle.setRadius(5.0);
        circle.setName("Updated Circle");
        std::cout << "\nAfter modification:" << std::endl;
        circle.display();
    }
};

int main() {
    std::cout << "=== Program Start ===" << std::endl;

    // 创建组合对象
    ShapeContainer container(3.0, "MyCircle");
    container.demonstrateFeatures();

    std::cout << "\n=== Program End ===" << std::endl;
    return 0;
}