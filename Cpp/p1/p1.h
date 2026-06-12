#ifndef P1_H
#define P1_H

#include <cstring>

class MyString {
private:
    char* data;
    int length;

public:
    // 构造函数
    MyString(const char* str = NULL);
    
    // 拷贝构造函数
    MyString(const MyString& other);
    
    // 析构函数
    ~MyString();
    
    // 赋值运算符重载
    MyString& operator=(const MyString& other);
    
    // 获取字符串长度
    int getLength() const;
    
    // 获取字符串
    const char* str() const;

    // 字符串连接
    MyString operator+(const MyString& other) const;
    MyString& operator+=(const MyString& other);
    
    // 字符串比较
    bool operator==(const MyString& other) const;
    bool operator!=(const MyString& other) const;
    bool operator<(const MyString& other) const;
    bool operator>(const MyString& other) const;
    

    // 字符串查找
    int find(const MyString& substr, int pos = 0) const;
    
    // 字符串截取
    MyString substr(int pos, int len) const;
    
    // 字符串清空
    void clear();
    
    // 判断是否为空
    bool empty() const;
};

#endif