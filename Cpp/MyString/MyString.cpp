#include "MyString.h"
#include <cstring> // 必须包含，用于 strlen, strcpy 等
#include <iostream>

// 默认构造
MyString::MyString() : m_data(new char[1]{'\0'}), m_length(0) {
}

// 带参构造
MyString::MyString(const char* str) {
    if (str == nullptr) {
        m_length = 0;
        m_data = new char[1]{'\0'};
    } else {
        m_length = std::strlen(str);
        m_data = new char[m_length + 1];
        std::strcpy(m_data, str);
    }
}

// 拷贝构造 (深拷贝)
MyString::MyString(const MyString& other) : m_length(other.m_length) {
    m_data = new char[m_length + 1];
    std::strcpy(m_data, other.m_data);
}

// 移动构造
MyString::MyString(MyString&& other) noexcept : m_data(nullptr), m_length(0) {
    // 窃取资源
    m_data = other.m_data;
    m_length = other.m_length;

    // 置空原对象
    other.m_data = nullptr;
    other.m_length = 0;
}

// 析构
MyString::~MyString() {
    delete[] m_data; // delete nullptr 是安全的
}

// 交换函数
void MyString::swap(MyString& other) noexcept {
    using std::swap;
    swap(m_data, other.m_data);
    swap(m_length, other.m_length);
}

// 赋值运算符 (Copy-and-Swap)
MyString& MyString::operator=(MyString other) {
    swap(other); // 交换资源，原来的资源会随着 other 的析构而释放
    return *this;
}

// 获取长度
size_t MyString::length() const {
    return m_length;
}

// 判断是否为空
bool MyString::isEmpty() const {
    return m_length == 0;
}

// 获取 C 风格字符串
const char* MyString::c_str() const {
    return m_data;
}

// 索引访问 (非 const)
char& MyString::operator[](size_t index) {
    return m_data[index];
}

// 索引访问 (const)
const char& MyString::operator[](size_t index) const {
    return m_data[index];
}

// += 运算符
MyString& MyString::operator+=(const MyString& other) {
    size_t new_len = m_length + other.m_length;
    char* new_data = new char[new_len + 1];

    if (m_data) std::strcpy(new_data, m_data);
    else new_data[0] = '\0'; // 防止 m_data 为空（移动后）

    if (other.m_data) std::strcat(new_data, other.m_data);

    delete[] m_data;
    m_data = new_data;
    m_length = new_len;
    return *this;
}

// + 运算符利用 += 实现
MyString MyString::operator+(const MyString& other) const {
    MyString temp(*this); // 拷贝当前对象
    temp += other;        // 追加
    return temp;          // 返回
}

// 相等比较
bool MyString::operator==(const MyString& other) const {
    if (m_length != other.m_length) return false;
    return std::strcmp(m_data, other.m_data) == 0;
}

// 不等比较
bool MyString::operator!=(const MyString& other) const {
    return !(*this == other);
}

// 子串截取
MyString MyString::substr(size_t pos, size_t len) const {
    // 边界处理：如果起始位置超过字符串长度，返回空串
    if (pos >= m_length) {
        return MyString();
    }
    // 长度修正：如果请求长度超过剩余长度，截取到末尾
    if (pos + len > m_length) {
        len = m_length - pos;
    }

    // 创建临时缓冲区
    char* sub_buffer = new char[len + 1];
    std::strncpy(sub_buffer, m_data + pos, len);
    sub_buffer[len] = '\0'; // 确保 null 结尾

    MyString subStr(sub_buffer);
    delete[] sub_buffer;
    return subStr;
}

// 字符查找
int MyString::find(char ch) const {
    const char* ptr = std::strchr(m_data, ch);
    if (ptr == nullptr) {
        return -1;
    }
    return static_cast<int>(ptr - m_data);
}

// 输出流重载
std::ostream& operator<<(std::ostream& os, const MyString& str) {
    if(str.m_data) os << str.m_data;
    return os;
}