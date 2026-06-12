#include "p1.h"
#include <cstring>
#include <cassert>

// 构造函数
MyString::MyString(const char* str) {
    if (str == NULL) {
        length = 0;
        data = new char[1];
        data[0] = '\0';
    } else {
        length = strlen(str);
        data = new char[length + 1];
        strcpy(data, str);
    }
}

// 拷贝构造函数
MyString::MyString(const MyString& other) {
    length = other.length;
    data = new char[length + 1];
    strcpy(data, other.data);
}

// 析构函数
MyString::~MyString() {
    delete[] data;
    data = NULL;
    length = 0;
}

// 赋值运算符重载
MyString& MyString::operator=(const MyString& other) {
    if (this != &other) {
        delete[] data;
        length = other.length;
        data = new char[length + 1];
        strcpy(data, other.data);
    }
    return *this;
}

// 获取字符串长度
int MyString::getLength() const {
    return length;
}

// 获取字符串
const char* MyString::str() const {
    return data;
}

// 字符串连接
MyString MyString::operator+(const MyString& other) const {
    MyString result;
    delete[] result.data;
    
    result.length = length + other.length;
    result.data = new char[result.length + 1];
    
    strcpy(result.data, data);
    strcat(result.data, other.data);
    
    return result;
}

MyString& MyString::operator+=(const MyString& other) {
    *this = *this + other;
    return *this;
}

// 字符串比较
bool MyString::operator==(const MyString& other) const {
    return strcmp(data, other.data) == 0;
}

bool MyString::operator!=(const MyString& other) const {
    return !(*this == other);
}

bool MyString::operator<(const MyString& other) const {
    return strcmp(data, other.data) < 0;
}

bool MyString::operator>(const MyString& other) const {
    return strcmp(data, other.data) > 0;
}


// 字符串查找
int MyString::find(const MyString& substr, int pos) const {
    if (pos < 0 || pos >= length || substr.length == 0) {
        return -1;
    }
    
    const char* result = strstr(data + pos, substr.data);
    if (result == NULL) {
        return -1;
    }
    
    return result - data;
}

// 字符串截取
MyString MyString::substr(int pos, int len) const {
    if (pos < 0 || pos >= length || len <= 0) {
        return MyString("");
    }
    
    int actualLen = (pos + len <= length) ? len : length - pos;
    char* temp = new char[actualLen + 1];
    strncpy(temp, data + pos, actualLen);
    temp[actualLen] = '\0';
    
    MyString result(temp);
    delete[] temp;
    return result;
}

// 字符串清空
void MyString::clear() {
    delete[] data;
    length = 0;
    data = new char[1];
    data[0] = '\0';
}

// 判断是否为空
bool MyString::empty() const {
    return length == 0;
}