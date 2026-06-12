#include <iostream>
#include "Vector.h"
#include "Complex.h"
using namespace std;

// 测试函数
void testAnyDimVector() {
    // -------------------------- 测试3维int向量 --------------------------
    Vector<int> v1(3, 2);    // (2,2,2)
    Vector<int> v2{1, 3, 5}; // (1,3,5)
    cout << "=== 3维int向量测试 ===" << endl;
    cout << "v1 = " << v1 << ", v2 = " << v2 << endl;

    // 索引测试（包含越界测试）
    cout << "v1[0] = " << v1[0] << ", v2[2] = " << v2[2] << endl;
    const Vector<int> cv3 = {10, 20, 30};
    cout << "常量向量cv3[1] = " << cv3[1] << endl;
    cout << "cv3[5] = " << cv3[5] << endl; // 索引越界测试

    // 基本运算测试
    cout << "v1 + v2 = " << v1 + v2 << endl;
    cout << "v1 - v2 = " << v1 - v2 << endl;
    cout << "v1 * v2 = " << v1 * v2 << endl; // 点积：2*1 + 2*3 + 2*5 = 18
    cout << "v1 * 3 = " << v1 * 3 << endl;   // 向量×标量：(6,6,6)
    cout << "3 * v1 = " << 3 * v1 << endl;   // 标量×向量：(6,6,6)

    // 自增运算符测试
    v1 += v2;
    cout << "v1 += v2 后：" << v1 << endl; // 预期(3,5,7)
    v1 *= 2;
    cout << "v1 *= 2 后：" << v1 << endl;  // 预期(6,10,14)

    // 维度不匹配测试
    cout << "\n=== 维度不匹配测试 ===" << endl;
    Vector<int> v3(2, 1); // 2维向量
    Vector<int> v4 = v1 + v3; // 3维 + 2维（直接执行，输出错误提示）
    cout << "v1 + v3 的结果（无效）：" << v4 << endl;

    // -------------------------- 测试复数向量 --------------------------
    cout << "\n=== 复数向量测试 ===" << endl;
    Vector<Complex> cv1 = {Complex(1,2), Complex(3,4), Complex(5,6)};  // 3维复数向量
    Vector<Complex> cv2 = {Complex(2,1), Complex(4,3), Complex(6,5)};  // 3维复数向量
    Complex scalar(2,0);  // 标量（实部2，虚部0）
    Complex zero(0,0);    // 零复数（用于除法错误测试）

    cout << "cv1 = " << cv1 << endl;
    cout << "cv2 = " << cv2 << endl;
    cout << "scalar = " << scalar << endl;
    cout << "------------------------" << endl;

    // 复数向量运算
    Vector<Complex> cv_add = cv1 + cv2;
    cout << "cv1 + cv2 = " << cv_add << endl;
    Vector<Complex> cv_sub = cv1 - cv2;
    cout << "cv1 - cv2 = " << cv_sub << endl;

    // 复数点积
    Complex cv_dot = cv1 * cv2;
    cout << "cv1 · cv2 = " << cv_dot << endl;

    // 向量与标量乘法（左乘+右乘）
    Vector<Complex> cv_mul1 = cv1 * scalar;
    Vector<Complex> cv_mul2 = scalar * cv1;
    cout << "cv1 * scalar = " << cv_mul1 << endl;
    cout << "scalar * cv1 = " << cv_mul2 << endl;

    // 向量与标量除法（包含除数为0测试）
    cout << "cv1 / scalar = " << cv1 / scalar << endl;
    cout << "cv1 / zero = " << cv1 / zero << endl; // 除数为0测试

    // 向量累加
    Vector<Complex> cv_acc = cv1;
    cv_acc += cv2;
    cout << "cv1 += cv2 → " << cv_acc << endl;

    // 向量相等判断
    cout << "cv1 == cv2 ? " << (cv1 == cv2 ? "Yes" : "No") << endl;
    cout << "cv_add == cv_acc ? " << (cv_add == cv_acc ? "Yes" : "No") << endl;
}

int main() {
    testAnyDimVector();
    return 0;
}