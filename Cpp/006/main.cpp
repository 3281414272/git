#include "QuadraticEquation.h"
#include <iostream>
using namespace std;

int main() {
    // 两个不同实根：2x² + 3x - 5 = 0
    cout << "两个不同实根" << endl;
    QuadraticEquation eq1(2, 3, -5);
    cout << "判别式" << eq1.getDiscriminant() << endl;
    cout << "根1" << eq1.getRoot1() << endl;
    cout << "根2" << eq1.getRoot2() << endl << endl;

    // 两个相等实根：x² - 4x + 4 = 0
    cout << "两个相等实根" << endl;
    QuadraticEquation eq2(1, -4, 4);
    cout << "判别式：" << eq2.getDiscriminant() << endl;
    cout << "根1" << eq2.getRoot1() << endl;
    cout << "根2" << eq2.getRoot2() << endl << endl;

    // 无实根：x² + 2x + 5 = 0
    cout << "无实根" << endl;
    QuadraticEquation eq3(1, 2, 5);
    cout << "判别式：" << eq3.getDiscriminant() << endl;
    eq3.getRoot1();
    eq3.getRoot2();
    cout << endl;

    return 0;
}