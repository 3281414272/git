#include "Vector.h" // 注意文件名大小写匹配
#include <iostream>
#include <new>

template <typename T>
VECTOR<T>::VECTOR(size_t n, const T& val) : size(n) {
    try {
        data = new T[size];
    } catch (const std::bad_alloc& e) {
        throw MemoryAllocationException("VECTOR构造: 内存分配失败");
    }
    for (size_t i = 0; i < size; ++i) {
        data[i] = val;
    }
}

template <typename T>
VECTOR<T>::VECTOR(std::initializer_list<T> il) : size(il.size()) {
    try {
        data = new T[size];
    } catch (const std::bad_alloc& e) {
        throw MemoryAllocationException("VECTOR初始化列表: 内存分配失败");
    }
    size_t i = 0;
    for (const T& elem : il) {
        data[i++] = elem;
    }
}

template <typename T>
VECTOR<T>::VECTOR(const VECTOR& other) : size(other.size) {
    try {
        data = new T[size];
    } catch (const std::bad_alloc& e) {
        throw MemoryAllocationException("VECTOR拷贝构造: 内存分配失败");
    }
    for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
    }
}

template <typename T>
VECTOR<T>::VECTOR(VECTOR&& other) noexcept
    : data(other.data), size(other.size) {
    other.data = nullptr;
    other.size = 0;
}

template <typename T>
VECTOR<T>::~VECTOR() {
    delete[] data;
}

template <typename T>
VECTOR<T>& VECTOR<T>::operator=(const VECTOR& other) {
    if (this != &other) {
        T* new_data = nullptr;
        try {
            new_data = new T[other.size]; // 先分配新内存，防止分配失败破坏原对象
        } catch (const std::bad_alloc& e) {
            throw MemoryAllocationException("VECTOR赋值: 内存分配失败");
        }

        delete[] data;
        data = new_data;
        size = other.size;

        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
    return *this;
}

template <typename T>
VECTOR<T>& VECTOR<T>::operator=(VECTOR&& other) noexcept {
    if (this != &other) {
        delete[] data;
        data = other.data;
        size = other.size;
        other.data = nullptr;
        other.size = 0;
    }
    return *this;
}

template <typename T>
T& VECTOR<T>::operator[](size_t idx) {
    if (idx >= size) {
        throw OutOfBoundsException("VECTOR[]: 索引越界");
    }
    return data[idx];
}

template <typename T>
const T& VECTOR<T>::operator[](size_t idx) const {
    if (idx >= size) {
        throw OutOfBoundsException("VECTOR[] const: 索引越界");
    }
    return data[idx];
}

template <typename T>
size_t VECTOR<T>::getSize() const {
    return size;
}

template <typename T>
bool VECTOR<T>::isEmpty() const {
    return size == 0;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const VECTOR<T>& vec) {
    for (size_t i = 0; i < vec.size; ++i) {
        os << vec.data[i];
    }
    return os;
}

template <typename T>
std::istream& operator>>(std::istream& is, VECTOR<T>& vec) {
    char temp;
    vec.resize(0);
    while (is.get(temp) && temp != '\n') {
        size_t old_size = vec.getSize();
        vec.resize(old_size + 1);
        vec[old_size] = temp;
    }
    is.clear();
    return is;
}

// 显式实例化
template class VECTOR<char>;
template std::ostream& operator<<(std::ostream&, const VECTOR<char>&);
template std::istream& operator>>(std::istream&, VECTOR<char>&);