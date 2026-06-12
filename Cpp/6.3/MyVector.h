#ifndef MYVECTOR_H
#define MYVECTOR_H

#include <iostream>
#include <vector>

class MyVector {
public:
    // 构造函数
    explicit MyVector(int dimension = 0);

    // 1. 拷贝构造函数
    MyVector(const MyVector &vec);

    // 2. 移动构造函数
    MyVector(MyVector &&vec) noexcept;

    // 3. 赋值运算符 (统一处理拷贝和移动，利用 Copy-and-Swap)
    MyVector &operator=(MyVector vec);

    // 析构函数
    ~MyVector();

    // 功能函数
    void Randomize();
    int GetDim() const { return n; } // 内联以提高效率

    // 下标运算符重载 (支持 v[i])
    double& operator[](int index);
    const double& operator[](int index) const;

    // 友元函数：加法
    friend MyVector operator+(const MyVector &a, const MyVector &b);

    // 友元函数：点乘
    friend double operator*(const MyVector &a, const MyVector &b);

    // 4. 重载输出流 (替代 Show)
    friend std::ostream& operator<<(std::ostream &os, const MyVector &vec);

private:
    int n;
    double *x;

    // 辅助函数：交换数据
    void swap(MyVector &other) noexcept;
};

#endif