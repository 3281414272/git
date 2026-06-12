#include "MyVector.h"
#include <cstdlib>
#include <algorithm>
#include <stdexcept>

using namespace std;

// 构造函数
MyVector::MyVector(int dimension) : n(dimension), x(nullptr) {
    if (n > 0) {
        x = new double[n](); // () 初始化为 0
    } else {
        n = 0;
    }
}

// 拷贝构造函数 (深拷贝)
MyVector::MyVector(const MyVector &vec) : n(vec.n), x(nullptr) {
    if (n > 0) {
        x = new double[n];
        std::copy(vec.x, vec.x + n, x); // 使用标准库复制，通常比手写循环快
    }
}

// [优化] 移动构造函数 (浅拷贝/资源窃取)
MyVector::MyVector(MyVector &&vec) noexcept : n(0), x(nullptr) {
    // 接管 vec 的资源
    swap(vec);
}

// [优化] 赋值运算符 (Copy-and-Swap 惯用法)
// 注意参数是传值 (MyVector vec)，这会自动调用拷贝或移动构造
MyVector &MyVector::operator=(MyVector vec) {
    swap(vec);
    return *this;
}

// 析构函数
MyVector::~MyVector() {
    delete[] x;
}

// 交换函数
void MyVector::swap(MyVector &other) noexcept {
    std::swap(n, other.n);
    std::swap(x, other.x);
}

// 设置随机值
void MyVector::Randomize() {
    for (int i = 0; i < n; i++) {
        x[i] = rand() % 10;
    }
}

// 下标访问 (非 const)
double& MyVector::operator[](int index) {
    if (index < 0 || index >= n) throw out_of_range("Index out of bounds");
    return x[index];
}

// 下标访问 (const)
const double& MyVector::operator[](int index) const {
    if (index < 0 || index >= n) throw out_of_range("Index out of bounds");
    return x[index];
}

// 重载输出流
std::ostream& operator<<(std::ostream &os, const MyVector &vec) {
    if (vec.n == 0) {
        os << "()";
        return os;
    }
    os << "(" << vec.x[0];
    for (int i = 1; i < vec.n; i++) {
        os << ", " << vec.x[i];
    }
    os << ")";
    return os;
}

// 向量加法
MyVector operator+(const MyVector &a, const MyVector &b) {
    if (a.n != b.n) {
        // 抛出异常比返回空向量更好，因为维度不匹配是逻辑错误
        throw std::invalid_argument("Vector dimensions must match for addition");
    }

    MyVector result(a.n);
    for (int i = 0; i < a.n; i++) {
        result.x[i] = a.x[i] + b.x[i];
    }
    return result;
}

// 向量点乘
double operator*(const MyVector &a, const MyVector &b) {
    if (a.n != b.n) {
        throw std::invalid_argument("Vector dimensions must match for dot product");
    }
    double result = 0;
    for (int i = 0; i < a.n; i++) {
        result += a.x[i] * b.x[i];
    }
    return result;
}