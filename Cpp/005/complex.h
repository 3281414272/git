#include <iostream>
class Complex {
public:
    double real; 
    double imag; 

    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    Complex operator+(const Complex& other) {
        return Complex(real + other.real, imag + other.imag);
    }

    Complex operator-(const Complex& other) {
        return Complex(real - other.real, imag - other.imag);
    }

    void display() {
        std::cout << real << " + " << imag << "i" << std::endl;
    }
};