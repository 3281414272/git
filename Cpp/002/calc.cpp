#include "calc.h"
#include<iostream>
#include <cmath>
using namespace std;
void calc(double a, double b, double c) {
    double discriminant = b * b - 4 * a * c;
    if (discriminant > 0) {
        double root1 = (-b + sqrt(discriminant)) / (2 * a);
        double root2 = (-b - sqrt(discriminant)) / (2 * a);
        cout << "方程有两个不同的实数根: " << root1 << " 和 " << root2 << endl;
    } else if (discriminant == 0) {
        double root = -b / (2 * a);
        cout << "方程有一个实数根: " << root << endl;
    } else {
       double realPart = -b / (2 * a);
       double imagPart = sqrt(-discriminant) / (2 * a);
        cout << "方程有两个复数根: " << realPart << " + " << imagPart << "i 和 "
                << realPart << " - " << imagPart << "i" << endl;
    }
}
