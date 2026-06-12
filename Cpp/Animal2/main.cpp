#include "Animal.h"

int main() {
    // 测试1：基类指针
    testPtrCompatibility();

    // 测试2：基类引用
    Dog testDog("拉拉", 3, "拉布拉多");
    testRefCompatibility(testDog);

    // 测试3：对象切片
    testObjectSlice();

    // 测试4：函数参数
    testParamCompatibility();

    // 测试5：向下转型
    testDownCast();

    return 0;
}