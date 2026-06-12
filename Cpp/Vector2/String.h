#ifndef STRING_H
#define STRING_H

#include "VECTOR.h"
#include <cstring>
#include "Exception.h"  // 引入自定义异常

class String : public VECTOR<char> {
public:
    // 构造函数
    String(const char* str = "");
    String(size_t n, char c = '\0');
    String(const String& other) = default;  // 显式声明拷贝构造
    String(String&& other) noexcept = default;

    // 显式声明拷贝赋值
    String& operator=(const String& other) = default;
    String& operator=(String&& other) noexcept = default;

    // 重写纯虚函数
    void resize(size_t new_size, const char& val = '\0') override;

    // 运算符重载
    String& operator=(const char* str);
    String operator+(const String& other) const;
    String operator+(const char* str) const;
    String& operator+=(const String& other);
    String& operator+=(const char* str);
    
    // 字符串特有操作
    const char* c_str() const;
    int compare(const String& other) const;
};

#endif