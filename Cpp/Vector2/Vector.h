#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
#include <initializer_list>
#include "Exception.h"  // 引入自定义异常

template <typename T>
class VECTOR {
protected:
    T* data;
    size_t size;

public:
    // 构造函数与析构函数
    VECTOR(size_t n = 0, const T& val = T());
    VECTOR(std::initializer_list<T> il);
    VECTOR(const VECTOR& other);
    VECTOR(VECTOR&& other) noexcept;
    virtual ~VECTOR();

    // 纯虚函数（抽象类）
    virtual void resize(size_t new_size, const T& val = T()) = 0;

    // 运算符重载（成员函数）
    VECTOR& operator=(const VECTOR& other);
    VECTOR& operator=(VECTOR&& other) noexcept;
    T& operator[](size_t idx);
    const T& operator[](size_t idx) const;

    // 工具函数
    size_t getSize() const;
    bool isEmpty() const;

    // 友元声明（输出运算符）
    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const VECTOR<U>& vec);
};

// 输入运算符声明（普通函数）
template <typename T>
std::istream& operator>>(std::istream& is, VECTOR<T>& vec);

#endif