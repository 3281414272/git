#include <iostream>
#include <string>
#include "Mystring.h"
using namespace std;

class Point {
private:
    int x, y;
public:
    Point(int x_, int y_) : x(x_), y(y_) {
        cout << "Point 构造：(" << x << "," << y << ")" << endl;
    }

    ~Point() {
        cout << "Point 析构：(" << x << "," << y << ")" << endl;
    }

    void showPoint() const {
        cout << "圆心坐标：(" << x << "," << y << ")" << endl;
    }
};

// 基类：新增2个虚函数（calcArea计算面积、showInfo显示信息），完善多态体系
class Shape {
protected:
    char color;
    Mystring object_ID;
public:
    Shape(char c, const string& id) : color(c), object_ID(id) {
        cout << "Shape 构造：颜色=" << color << "，ID=" << object_ID.getStr() << endl;
    }

    Shape(const Shape& other) : color(other.color), object_ID(other.object_ID) {
        cout << "Shape 拷贝构造：颜色=" << color << "，ID=" << object_ID.getStr() << endl;
    }

    // 虚析构函数（核心：确保派生类析构被调用）
    virtual ~Shape() {
        cout << "Shape 析构：ID=" << object_ID.getStr() << endl;
    }

    // 虚函数1：绘制（原虚函数保留，完善实现）
    virtual void draw() const {
        cout << "绘制基础形状 | ID：" << object_ID.getStr() << " | 颜色：" << color << endl;
    }

    // 虚函数2：计算面积（基类无具体面积，返回0）
    virtual double calcArea() const {
        cout << "基础形状无具体面积，返回0" << endl;
        return 0.0;
    }

    // 虚函数3：显示完整信息（统一接口，派生类重写）
    virtual void showInfo() const {
        cout << "形状信息 | 类型：基础形状 | ID：" << object_ID.getStr() << " | 颜色：" << color << endl;
    }

    char getColor() const { return color; }
    string getID() const { return object_ID.getStr(); }

private:
    int borderWidth = 2;
public:
    void setBorderWidth(int w) { borderWidth = w; }
    void showBorder() const {
        cout << "形状边框宽度：" << borderWidth << endl;
    }
};

// 派生类Circle：重写所有虚函数，实现多态
class Circle : public Shape {
private:
    int radius;
    Point center;
public:
    Circle(char c, const string& id, int r, int x, int y)
        : Shape(c, id), radius(r), center(x, y) {
        cout << "Circle 构造：半径=" << radius << "，ID=" << getID() << endl;
    }

    Circle(const Circle& other)
        : Shape(other), radius(other.radius), center(other.center) {
        cout << "Circle 拷贝构造：半径=" << radius << "，ID=" << getID() << endl;
    }

    // 重写虚析构（override显式标识）
    ~Circle() override {
        cout << "Circle 析构：半径=" << radius << "，ID=" << getID() << endl;
    }

    // 重写虚函数1：绘制
    void draw() const override {
        cout << "绘制圆形 | ID：" << getID() << " | 颜色：" << color
             << " | 半径：" << radius << " | 圆心：";
        center.showPoint();
    }

    // 重写虚函数2：计算圆形面积（πr²，π取3.14）
    double calcArea() const override {
        double area = 3.14 * radius * radius;
        cout << "圆形面积计算：π×" << radius << "²=" << area << endl;
        return area;
    }

    // 重写虚函数3：显示圆形完整信息
    void showInfo() const override {
        cout << "形状信息 | 类型：圆形 | ID：" << getID() << " | 颜色：" << color
             << " | 半径：" << radius << " | 圆心：";
        center.showPoint();
    }

    void setRadius(int r) { radius = r; }
    void modifyBasePrivate(int w) {
        setBorderWidth(w);
    }
};

// 新增派生类Rectangle（矩形）：丰富多态测试场景
class Rectangle : public Shape {
private:
    int width, height;
public:
    Rectangle(char c, const string& id, int w, int h)
        : Shape(c, id), width(w), height(h) {
        cout << "Rectangle 构造：宽=" << width << "，高=" << height << "，ID=" << getID() << endl;
    }

    ~Rectangle() override {
        cout << "Rectangle 析构：宽=" << width << "，高=" << height << "，ID=" << getID() << endl;
    }

    // 重写所有虚函数
    void draw() const override {
        cout << "绘制矩形 | ID：" << getID() << " | 颜色：" << color
             << " | 宽：" << width << " | 高：" << height << endl;
    }

    double calcArea() const override {
        double area = width * height;
        cout << "矩形面积计算：" << width << "×" << height << "=" << area << endl;
        return area;
    }

    void showInfo() const override {
        cout << "形状信息 | 类型：矩形 | ID：" << getID() << " | 颜色：" << color
             << " | 宽：" << width << " | 高：" << height << endl;
    }
};

// 需求1：自由函数（形参分别为基类值传递、地址传递、引用绑定）
// 函数1：基类值传递（无多态，发生切片，仅调用基类函数）
void testValuePass(Shape s) {
    cout << "\n--- 基类值传递测试 ---" << endl;
    s.draw();
    s.calcArea();
    s.showInfo();
}

// 函数2：基类地址传递（有多态，调用派生类重写函数）
void testAddrPass(Shape* s_ptr) {
    cout << "\n--- 基类地址传递测试 ---" << endl;
    s_ptr->draw();
    s_ptr->calcArea();
    s_ptr->showInfo();
}

// 函数3：基类引用绑定（有多态，调用派生类重写函数）
void testRefPass(Shape& s_ref) {
    cout << "\n--- 基类引用绑定测试 ---" << endl;
    s_ref.draw();
    s_ref.calcArea();
    s_ref.showInfo();
}

// 需求2：测试普通析构vs虚析构（通过基类指针释放派生类对象）
// 子函数1：基类为虚析构（正常释放派生类+基类资源）
void testVirtualDestructor() {
    cout << "\n==================== 测试虚析构（正常释放） ====================" << endl;
    Shape* circle_ptr = new Circle('B', "C004", 12, 6, 6);
    Shape* rect_ptr = new Rectangle('Y', "R001", 8, 5);
    delete circle_ptr; // 虚析构：先析构Circle，再析构Shape
    delete rect_ptr;  // 虚析构：先析构Rectangle，再析构Shape
}

// 子函数2：基类为普通析构（仅释放基类，派生类资源泄漏）
// 临时定义基类Shape_NonVirtual（析构非虚），对比测试
class Shape_NonVirtual {
protected:
    Mystring object_ID;
public:
    Shape_NonVirtual(const string& id) : object_ID(id) {
        cout << "Shape_NonVirtual 构造：ID=" << object_ID.getStr() << endl;
    }

    // 普通析构（非虚）
    ~Shape_NonVirtual() {
        cout << "Shape_NonVirtual 析构：ID=" << object_ID.getStr() << endl;
    }

    virtual void draw() const { cout << "基础形状（非虚析构）" << endl; }
};

class Circle_NonVirtual : public Shape_NonVirtual {
private:
    int radius;
public:
    Circle_NonVirtual(const string& id, int r) : Shape_NonVirtual(id), radius(r) {
        cout << "Circle_NonVirtual 构造：半径=" << radius << "，ID=" << object_ID.getStr() << endl;
    }

    ~Circle_NonVirtual() {
        cout << "Circle_NonVirtual 析构：半径=" << radius << "，ID=" << object_ID.getStr() << endl;
    }

    void draw() const override { cout << "圆形（非虚析构）" << endl; }
};

void testNonVirtualDestructor() {
    cout << "\n==================== 测试普通析构（资源泄漏） ====================" << endl;
    Shape_NonVirtual* circle_non_ptr = new Circle_NonVirtual("C005", 15);
    delete circle_non_ptr; // 普通析构：仅析构Shape_NonVirtual，Circle_NonVirtual析构未调用（泄漏）
}

// 主测试函数
int main() {
    // 1. 测试自由函数（值传递、地址传递、引用绑定）
    cout << "==================== 1. 自由函数多态测试 ====================" << endl;
    Circle c1('R', "C001", 10, 5, 5);
    Rectangle r1('G', "R002", 10, 6);

    // 1.1 基类值传递（切片，无多态）
    testValuePass(c1);
    testValuePass(r1);

    // 1.2 基类地址传递（多态生效）
    testAddrPass(&c1);
    testAddrPass(&r1);

    // 1.3 基类引用绑定（多态生效）
    testRefPass(c1);
    testRefPass(r1);

    // 2. 测试虚析构vs普通析构（资源释放）
    testVirtualDestructor();
    testNonVirtualDestructor();

    return 0;
}