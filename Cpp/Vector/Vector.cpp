#include "Vector.h"
#include <iostream>

template <typename T>
bool Vector<T>::checkDimension(const Vector<T>& v) const {
    if (dim != v.dim) {
        cout << "错误：向量维度不匹配（当前向量" << dim << "维，目标向量" << v.dim << "维），无法进行该操作！" << endl;
        return false;
    }
    return true;
}

template <typename T>
Vector<T>::Vector(size_t d, const T& val) : dim(d) {
    data = new T[dim];
    for (size_t i = 0; i < dim; ++i) {
        data[i] = val;
    }
}

template <typename T>
Vector<T>::Vector(initializer_list<T> il) : dim(il.size()) {
    data = new T[dim];
    size_t i = 0;
    for (const T& elem : il) {
        data[i++] = elem;
    }
}

template <typename T>
Vector<T>::Vector(const Vector<T>& v) : dim(v.dim) {
    data = new T[dim];
    for (size_t i = 0; i < dim; ++i) {
        data[i] = v.data[i];
    }
}

template <typename T>
Vector<T>::~Vector() {
    delete[] data;
}

//赋值运算符
template <typename T>
Vector<T>& Vector<T>::operator=(const Vector<T>& v) {
    if (this == &v) return *this;
    delete[] data;
    dim = v.dim;
    data = new T[dim];
    for (size_t i = 0; i < dim; ++i) {
        data[i] = v.data[i];
    }
    return *this;
}

template <typename T>
Vector<T>::Vector(Vector<T>&& v) noexcept : data(v.data), dim(v.dim) {
    v.data = nullptr;
    v.dim = 0;
}

template <typename T>
Vector<T>& Vector<T>::operator=(Vector<T>&& v) noexcept {
    if (this == &v) return *this;
    delete[] data;
    data = v.data;
    dim = v.dim;
    v.data = nullptr;
    v.dim = 0;
    return *this;
}

//索引访问
template <typename T>
T& Vector<T>::operator[](size_t idx) {
    if (idx >= dim) {
        cout << "错误：向量索引越界（当前向量维度" << dim << "，访问索引" << idx << "）！" << endl;
        static T defaultVal;
        return defaultVal;
    }
    return data[idx];
}

template <typename T>
const T& Vector<T>::operator[](size_t idx) const {
    if (idx >= dim) {
        cout << "错误：向量索引越界（当前向量维度" << dim << "，访问索引" << idx << "）！" << endl;
        static T defaultVal;
        return defaultVal;
    }
    return data[idx];
}

//向量运算
template <typename T>
Vector<T> Vector<T>::operator+(const Vector<T>& v) const {
    if (!checkDimension(v)) {
        return Vector<T>();
    }
    Vector<T> res(dim);
    for (size_t i = 0; i < dim; ++i) {
        res.data[i] = data[i] + v.data[i];
    }
    return res;
}

template <typename T>
Vector<T> Vector<T>::operator-(const Vector<T>& v) const {
    if (!checkDimension(v)) {
        return Vector<T>();
    }
    Vector<T> res(dim);
    for (size_t i = 0; i < dim; ++i) {
        res.data[i] = data[i] - v.data[i];
    }
    return res;
}

template <typename T>
T Vector<T>::operator*(const Vector<T>& v) const {
    if (!checkDimension(v)) {
        return T();
    }
    T res = T();
    for (size_t i = 0; i < dim; ++i) {
        res += data[i] * v.data[i];
    }
    return res;
}

template <typename T>
Vector<T> Vector<T>::operator*(const T& scalar) const {
    Vector<T> res(dim);
    for (size_t i = 0; i < dim; ++i) {
        res.data[i] = data[i] * scalar;
    }
    return res;
}

template <typename T>
Vector<T> Vector<T>::operator/(const T& scalar) const {
    Vector<T> res(dim);
    for (size_t i = 0; i < dim; ++i) {
        res.data[i] = data[i] / scalar;
    }
    return res;
}

//自增运算符
template <typename T>
Vector<T>& Vector<T>::operator+=(const Vector<T>& v) {
    if (!checkDimension(v)) {
        return *this;
    }
    for (size_t i = 0; i < dim; ++i) {
        data[i] += v.data[i];
    }
    return *this;
}

template <typename T>
Vector<T>& Vector<T>::operator*=(const T& scalar) {
    for (size_t i = 0; i < dim; ++i) {
        data[i] *= scalar;
    }
    return *this;
}

//相等判断
template <typename T>
bool Vector<T>::operator==(const Vector<T>& v) const {
    if (dim != v.dim) return false;
    for (size_t i = 0; i < dim; ++i) {
        if (!(data[i] == v.data[i])) return false;
    }
    return true;
}

template <typename T>
size_t Vector<T>::getDimension() const {
    return dim;
}

//输出运算符
template <typename T>
ostream& operator<<(ostream& os, const Vector<T>& v) {
    os << "(";
    for (size_t i = 0; i < v.getDimension(); ++i) {
        os << v[i];
        if (i != v.getDimension() - 1) os << ", ";
    }
    os << ")";
    return os;
}

//标量左乘向量
template <typename T, typename Scalar>
Vector<T> operator*(const Scalar& scalar, const Vector<T>& v) {
    Vector<T> res(v.getDimension());
    for (size_t i = 0; i < v.getDimension(); ++i) {
        res[i] = scalar * v[i];
    }
    return res;
}

//显式实例化
template class Vector<int>;
template class Vector<Complex>;
template ostream& operator<< <int>(ostream&, const Vector<int>&);
template ostream& operator<< <Complex>(ostream&, const Vector<Complex>&);
template Vector<int> operator*<int, int>(const int&, const Vector<int>&);
template Vector<Complex> operator*<Complex, Complex>(const Complex&, const Vector<Complex>&);
template Vector<Complex> operator*<Complex, double>(const double&, const Vector<Complex>&);