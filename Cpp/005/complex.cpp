#include "complex.h"
#include <iostream>

Complex::Complex(double r, double i) : real(r), imag(i) {}

Complex Complex::operator+(const Complex& other) {
    return Complex(real + other.real, imag + other.imag);
}

Complex Complex::operator-(const Complex& other) {
    return Complex(real - other.real, imag - other.imag);
}

void Complex::display() {
    std::cout << real << " + " << imag << "i" << std::endl;
}