#include "QuadraticEquation.h"
#include <cmath> 
#include <iostream>
using namespace std;

QuadraticEquation::QuadraticEquation(double a, double b, double c) {
    if (a == 0) {
        cerr << "二次项系数a不能为0" << endl;
        exit(1); 
    }
    this->a = a;
    this->b = b;
    this->c = c;
}

double QuadraticEquation::getDiscriminant() const {
    return b * b - 4 * a * c;
}

double QuadraticEquation::getRoot1() const {
    double delta = getDiscriminant();
    if (delta < 0) {
        cerr << "判别式小于0无实根" << endl;
        return 0.0;
    }
    return (-b + sqrt(delta)) / (2 * a);
}

double QuadraticEquation::getRoot2() const {
    double delta = getDiscriminant();
    if (delta < 0) {
        cerr << "判别式小于0无实根" << endl;
        return 0.0;
    }
    return (-b - sqrt(delta)) / (2 * a);
}

