#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>
#include <cstring>
#include <utility>

class MyString {
private:
    char* m_data;
    size_t m_length; // 使用 size_t

public:
    // 构造与析构
    MyString();
    MyString(const char* str);
    MyString(const MyString& other); // 拷贝构造
    MyString(MyString&& other) noexcept; // 【新增】移动构造
    ~MyString();

    // 赋值 (统一使用 Copy-and-Swap，同时处理了拷贝赋值和移动赋值)
    MyString& operator=(MyString other);

    // 基础信息
    size_t length() const;
    bool isEmpty() const;
    const char* c_str() const;

    // 访问
    char& operator[](size_t index);
    const char& operator[](size_t index) const;

    // 操作
    MyString operator+(const MyString& other) const;
    MyString& operator+=(const MyString& other);
    // 比较运算符
    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;

    // 字符串操作
    MyString substr(size_t pos, size_t len) const; // 参数改为 size_t 适配新类型
    int find(char ch) const; // 保持 int 返回值以支持 -1

    void swap(MyString& other) noexcept;

    // 友元函数重载输出
    friend std::ostream& operator<<(std::ostream& os, const MyString& str);
};

#endif