#include <iostream>
#include "complex.h"

int main() {
    Complex c1(3.0, 4.0);
    Complex c2(1.0, 2.0);
    c1.display();
    c2.display();

    Complex c3 = c1 + c2;
    c3.display();

    Complex c4 = c1 - c2;
    c4.display();

    Complex* c5 = new Complex(5.0, 6.0);
    Complex* c6 = new Complex(2.0, 3.0);

    c5->display();
    c6->display();

    Complex* c7 = new Complex(*c5 + *c6);
    c7->display();
    Complex* array = new Complex[3];
    for (int i = 0; i < 3; ++i) {
        array[i] = Complex(i + 1, (i + 1) * 2);
    } 
    for (int i = 0; i < 3; ++i) {
        array[i].display();
    }
    delete c5;
    delete c6;
    delete c7;
    delete[] array;
    return 0;
}