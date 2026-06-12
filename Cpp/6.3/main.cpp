#include "MyVector.h"
#include <iostream>
#include <ctime>

using namespace std;

int main() {
    srand((unsigned)time(NULL));

    try {
        MyVector v1(3), v2(3);

        v1.Randomize();
        v2.Randomize();

        // 直接使用 cout << v1
        cout << "向量 v1: " << v1 << endl;
        cout << "向量 v2: " << v2 << endl;

        // 测试下标访问
        cout << "v1[0] 的值是: " << v1[0] << endl;

        MyVector v3 = v1 + v2;
        cout << "v1 + v2 = " << v3 << endl;

        double dotProduct = v1 * v2;
        cout << "v1 · v2 = " << dotProduct << endl;



    } catch (const std::exception& e) {
        cerr << "发生错误: " << e.what() << endl;
    }

    return 0;
}