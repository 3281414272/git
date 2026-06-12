#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
using namespace std;

class Complex {
private:
    double real;
    double imag;

public:
    // 构造函数
    Complex(double r = 0.0, double i = 0.0) : real(r), imag(i) {}

    // 访问器
    double getReal() const { return real; }
    double getImag() const { return imag; }

    // 运算符重载（支持向量运算需求）
    Complex operator+(const Complex& c) const;
    Complex operator-(const Complex& c) const;
    Complex operator*(const Complex& c) const;  // 复数乘法
    Complex operator*(double scalar) const;     // 复数与实标量乘法
    Complex operator/(double scalar) const;     // 复数与实标量除法
    Complex operator/(const Complex& c) const;  // 复数除法

    // 自增运算符
    Complex& operator+=(const Complex& c);
    Complex& operator*=(double scalar);
    Complex& operator*=(const Complex& c);  // 复数 ×= 复数

    // 相等判断
    bool operator==(const Complex& c) const;

    // 输出运算符
    friend ostream& operator<<(ostream& os, const Complex& c);
    // 实标量左乘复数
    friend Complex operator*(double scalar, const Complex& c);
};

#endif