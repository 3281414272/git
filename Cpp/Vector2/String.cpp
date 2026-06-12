#include "String.h"
#include <cstring>
#include <new>

String::String(const char* str) : VECTOR<char>(str ? std::strlen(str) : 0) {
    if (!str) {
        throw NullptrException("String构造: 输入指针为空");
    }
    for (size_t i = 0; i < size; ++i) {
        data[i] = str[i];
    }
}

String::String(size_t n, char c) : VECTOR<char>(n, c) {}

void String::resize(size_t new_size, const char& val) {
    char* new_data = nullptr;
    try {
        new_data = new char[new_size];
    } catch (const std::bad_alloc& e) {
        throw MemoryAllocationException("String resize: 内存分配失败");
    }

    size_t min_size = (size < new_size) ? size : new_size;

    // 复制原有数据
    for (size_t i = 0; i < min_size; ++i) {
        new_data[i] = data[i];
    }

    // 填充新数据
    for (size_t i = min_size; i < new_size; ++i) {
        new_data[i] = val;
    }

    delete[] data;
    data = new_data;
    size = new_size;
}

String& String::operator=(const char* str) {
    if (!str) {
        throw NullptrException("String赋值: 输入指针为空");
    }
    size_t len = std::strlen(str);
    resize(len);
    for (size_t i = 0; i < len; ++i) {
        data[i] = str[i];
    }
    return *this;
}

String String::operator+(const String& other) const {
    String result;
    // 预先分配内存以减少重新分配次数，需处理可能的异常
    try {
        result.resize(size + other.size);
    } catch (...) {
        throw; // 直接向上抛出
    }

    size_t i = 0;
    for (; i < size; ++i) {
        result[i] = data[i];
    }
    for (size_t j = 0; j < other.size; ++j, ++i) {
        result[i] = other.data[j];
    }
    return result;
}

String String::operator+(const char* str) const {
    if (!str) throw NullptrException("String + char*: 指针为空");
    return *this + String(str);
}

String& String::operator+=(const String& other) {
    size_t old_size = size;
    resize(size + other.size);
    for (size_t i = 0; i < other.size; ++i) {
        data[old_size + i] = other.data[i];
    }
    return *this;
}

String& String::operator+=(const char* str) {
    if (!str) throw NullptrException("String += char*: 指针为空");
    return *this += String(str);
}

const char* String::c_str() const {
    return data;
}

int String::compare(const String& other) const {
    size_t min_len = (size < other.size) ? size : other.size;
    for (size_t i = 0; i < min_len; ++i) {
        if (data[i] != other.data[i]) {
            return data[i] - other.data[i];
        }
    }
    return static_cast<int>(size - other.size);
}