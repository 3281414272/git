#include "p1.h"
#include <iostream>

int main() {
    // 测试构造函数
    MyString s1("Hello");
    MyString s2("World");
    MyString s3;
    
    std::cout << "s1: " << s1.str() << " (长度: " << s1.getLength() << ")" << std::endl;
    std::cout << "s2: " << s2.str() << " (长度: " << s2.getLength() << ")" << std::endl;
    std::cout << "s3: " << s3.str() << " (长度: " << s3.getLength() << ")" << std::endl;
    
    // 测试拷贝构造函数
    MyString s4(s1);
    std::cout << "s4(拷贝s1): " << s4.str() << std::endl;
    
    // 测试赋值运算符
    s3 = s2;
    std::cout << "s3(赋值s2): " << s3.str() << std::endl;
    
    // 测试字符串连接
    MyString s5 = s1 + " " + s2;
    std::cout << "s1 + \" \" + s2: " << s5.str() << std::endl;
    
    s1 += " there";
    std::cout << "s1 += \" there\": " << s1.str() << std::endl;
    
    // 测试字符串比较
    std::cout << "s1 == s4? " << (s1 == s4 ? "是" : "否") << std::endl;
    std::cout << "s2 == s3? " << (s2 == s3 ? "是" : "否") << std::endl;
    std::cout << "s1 > s2? " << (s1 > s2 ? "是" : "否") << std::endl;
    
    // 测试字符串查找
    int pos = s5.find("world");
    std::cout << "在s5中查找\"world\": " << (pos != -1 ? "找到，位置在" : "未找到") << pos << std::endl;
    
    // 测试字符串截取
    MyString s6 = s5.substr(0, 5);
    std::cout << "s5.substr(0,5): " << s6.str() << std::endl;
    
    // 测试清空和判空
    std::cout << "s6是否为空? " << (s6.empty() ? "是" : "否") << std::endl;
    s6.clear();
    std::cout << "s6清空后是否为空? " << (s6.empty() ? "是" : "否") << std::endl;
    
    return 0;
}