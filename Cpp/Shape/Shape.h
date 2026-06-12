#ifndef SHAPE_H
#define SHAPE_H

#include <string>

// 基类 Shape
class Shape {
public:
    Shape();  // 默认构造函数
    Shape(const std::string& name, int id);  // 参数化构造函数
    virtual ~Shape();  // 虚析构函数

    // 公共成员函数
    virtual double area() const = 0;  // 纯虚函数
    virtual double perimeter() const = 0;  // 纯虚函数
    virtual void display() const;  // 虚函数

    // 公共访问器
    std::string getName() const;
    int getId() const;
    void setName(const std::string& name);
    void setId(int id);

protected:
    // 受保护成员，派生类可以直接访问
    std::string name;
    int id;

private:
    // 私有成员，派生类不能直接访问
    static int nextId;  // 静态成员，用于自动生成ID
    int generateId();   // 私有辅助函数
};

// Circle 类公开继承 Shape
class Circle : public Shape {
public:
    Circle();  // 默认构造函数
    Circle(double radius, const std::string& name = "Circle");  // 参数化构造函数
    ~Circle() override;  // 重写析构函数

    // 重写基类纯虚函数
    double area() const override;
    double perimeter() const override;
    void display() const override;

    // Circle特有的成员函数
    double getRadius() const;
    void setRadius(double radius);

    // 演示对基类protected成员的访问
    void demonstrateProtectedAccess();

    // 演示无法访问基类private成员
    // void tryAccessPrivate(); // 这会编译错误

private:
    double radius;
};

#endif // SHAPE_H