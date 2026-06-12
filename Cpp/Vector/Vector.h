#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
#include <initializer_list>
#include "Complex.h"
using namespace std;

template <typename T>
class Vector;

template <typename T>
ostream& operator<<(ostream& os, const Vector<T>& v);

template <typename T>
class Vector {
private:
    T* data;
    size_t dim;

    bool checkDimension(const Vector<T>& v) const;

public:
    Vector(size_t d = 0, const T& val = T());
    Vector(initializer_list<T> il);
    Vector(const Vector<T>& v);
    ~Vector();

    Vector<T>& operator=(const Vector<T>& v);
    Vector(Vector<T>&& v) noexcept;
    Vector<T>& operator=(Vector<T>&& v) noexcept;

    T& operator[](size_t idx);
    const T& operator[](size_t idx) const;

    // 向量运算
    Vector<T> operator+(const Vector<T>& v) const;
    Vector<T> operator-(const Vector<T>& v) const;
    T operator*(const Vector<T>& v) const; // 点积
    Vector<T> operator*(const T& scalar) const; // 向量×标量
    Vector<T> operator/(const T& scalar) const; // 向量÷标量

    // 自增运算符
    Vector<T>& operator+=(const Vector<T>& v);
    Vector<T>& operator*=(const T& scalar);

    // 向量相等判断
    bool operator==(const Vector<T>& v) const;

    size_t getDimension() const;

    friend ostream& operator<< <T>(ostream& os, const Vector<T>& v);
};

// 标量左乘向量
template <typename T, typename Scalar>
Vector<T> operator*(const Scalar& scalar, const Vector<T>& v);

#endif