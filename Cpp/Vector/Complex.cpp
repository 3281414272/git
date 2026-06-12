#include "Complex.h"
#include <cmath>
#include <iostream>

// 复数加法
Complex Complex::operator+(const Complex& c) const {
    return Complex(real + c.real, imag + c.imag);
}

// 复数减法
Complex Complex::operator-(const Complex& c) const {
    return Complex(real - c.real, imag - c.imag);
}

// 复数乘法
Complex Complex::operator*(const Complex& c) const {
    double r = real * c.real - imag * c.imag;
    double i = real * c.imag + imag * c.real;
    return Complex(r, i);
}

// 复数 × 实标量
Complex Complex::operator*(double scalar) const {
    return Complex(real * scalar, imag * scalar);
}

// 复数 ÷ 实标量
Complex Complex::operator/(double scalar) const {
    if (scalar == 0) {
        cout << "错误：复数除法的实标量不能为0！" << endl;
        return Complex(0, 0); // 返回默认值，避免崩溃
    }
    return Complex(real / scalar, imag / scalar);
}

// 复数除法
Complex Complex::operator/(const Complex& c) const {
    double denominator = c.real * c.real + c.imag * c.imag;
    if (denominator == 0) {
        cout << "错误：复数除数不能为零向量！" << endl;
        return Complex(0, 0); // 返回默认值
    }
    double r = (real * c.real + imag * c.imag) / denominator;
    double i = (imag * c.real - real * c.imag) / denominator;
    return Complex(r, i);
}

// 复数累加
Complex& Complex::operator+=(const Complex& c) {
    real += c.real;
    imag += c.imag;
    return *this;
}

// 复数 ×= 实标量
Complex& Complex::operator*=(double scalar) {
    real *= scalar;
    imag *= scalar;
    return *this;
}

// 复数 ×= 复数
Complex& Complex::operator*=(const Complex& c) {
    *this = *this * c;
    return *this;
}

// 复数相等判断
bool Complex::operator==(const Complex& c) const {
    return fabs(real - c.real) < 1e-6 && fabs(imag - c.imag) < 1e-6;
}

// 复数输出
ostream& operator<<(ostream& os, const Complex& c) {
    os << "(" << c.real << (c.imag >= 0 ? "+" : "") << c.imag << "i)";
    return os;
}

// 实标量左乘复数
Complex operator*(double scalar, const Complex& c) {
    return Complex(c.real * scalar, c.imag * scalar);
}