#include <iostream>
#include "String.h"
#include "Exception.h" // 包含自定义异常头文件

void testString() {
    try {
        // --- 基础功能测试 ---
        String str1 = "Hello";
        String str2 = str1;

        std::cout << "基础测试通过: str1=" << str1 << std::endl;

        // --- 异常测试场景 ---
        std::cout << "\n=== 开始异常处理测试 ===" << std::endl;

        // 测试1：越界访问异常
        std::cout << "\n[测试1] 越界访问:" << std::endl;
        try {
            String shortStr = "test";  // 长度为4 (0-3)
            std::cout << "尝试访问索引10..." << std::endl;
            char c = shortStr[10];     // 应该抛出 OutOfBoundsException
            std::cout << "错误：未触发异常，获取值：" << c << std::endl;
        } catch (const OutOfBoundsException& e) {
            std::cout << "-> 成功捕获越界异常: " << e.what() << std::endl;
        } catch (...) {
            std::cout << "-> 错误：捕获了非预期的异常类型" << std::endl;
        }

        // 测试2：空指针构造异常
        std::cout << "\n[测试2] 空指针构造:" << std::endl;
        try {
            const char* nullPtr = nullptr;
            std::cout << "尝试用空指针初始化String..." << std::endl;
            String nullStr(nullPtr);  // 应该抛出 NullptrException
            std::cout << "错误：未触发异常" << std::endl;
        } catch (const NullptrException& e) {
            std::cout << "-> 成功捕获空指针异常: " << e.what() << std::endl;
        } catch (...) {
            std::cout << "-> 错误：捕获了非预期的异常类型" << std::endl;
        }

        // 测试3：大内存分配异常
        std::cout << "\n[测试3] 内存分配失败:" << std::endl;
        try {
            // 尝试分配极其巨大的内存空间
            size_t hugeSize = static_cast<size_t>(-1) / 2;
            std::cout << "尝试分配巨大内存..." << std::endl;
            String hugeStr(hugeSize, 'a'); // 应该抛出 MemoryAllocationException
            std::cout << "错误：未触发异常（或者是你的电脑内存太大了！）" << std::endl;
        } catch (const MemoryAllocationException& e) {
            std::cout << "-> 成功捕获内存异常: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cout << "-> 捕获标准异常: " << e.what() << std::endl;
        }

        std::cout << "\n=== 异常测试结束 ===" << std::endl;

    } catch (const std::exception& e) {
        std::cout << "\n测试过程中发生未捕获的异常：" << e.what() << std::endl;
    }
}

int main() {
    testString();
    return 0;
}