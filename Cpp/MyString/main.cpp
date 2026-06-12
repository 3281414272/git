#include "MyString.h"
#include <iostream>
#include <string>
void TestString() {
    std::cout << "===开始测试 MyString所有功能===" << std::endl;
    int passCount = 0, totalCount = 12;

    // 1. 测试默认构造
    std::cout << "\n1. 测试默认构造:";
    MyString s1;
    if (s1.isEmpty() && s1.length() == 0 && std::string(s1.c_str()) == "") {
        std::cout << "测试通过";
        passCount++;
    } else {
        std::cout << "测试失败(预期空串,实际:" << (s1.c_str() ? s1.c_str() : "NULL") << ")";
    }

    // 2. 测试常量字符串构造(含中文字符)
    std::cout << "\n2. 测试常量构造(中文字符):";
    MyString s2("自定义字符串");
    if (std::string(s2.c_str()) == "自定义字符串") {
        std::cout << "测试通过(内容:" << s2.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(预期\"自定义字符串\",实际:" << s2.c_str() << ")";
    }

    // 3. 测试索引访问
    // 【修改2】优化后的类去除了强制越界检查以提升性能，因此删除了 s3[100] 的测试
    std::cout << "\n3. 测试索引访问:";
    MyString s3("test");
    const MyString s33("test");
    std::cout << " s33[1]=" << s33[1] << " ";
    s3[1] = 'E'; // 修改正常索引
    bool idxOk = (std::string(s3.c_str()) == "tEst");
    if (idxOk) {
        std::cout << "测试通过(修改后:" << s3.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(索引修改异常)";
    }

    // 4. 测试拷贝构造
    std::cout << "\n4. 测试拷贝构造:";
    MyString s4(s3);
    s4[0] = 'T'; // 修改拷贝对象
    if (std::string(s3.c_str()) == "tEst" && std::string(s4.c_str()) == "TEst") {
        std::cout << "测试通过(原串:" << s3.c_str() << ",拷贝串:" << s4.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(拷贝后内存未独立)";
    }

    // 5. 测试赋值运算符
    std::cout << "\n5. 测试赋值运算符:";
    MyString s5("old"), s6;
    s5 = s5; // 自我赋值
    s6 = s5; // 普通赋值
    s6[0] = 'N';
    bool assignOk = (std::string(s5.c_str()) == "old") && (std::string(s6.c_str()) == "Nld");
    if (assignOk) {
        std::cout << "测试通过(原串:" << s5.c_str() << ",赋值串:" << s6.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(自我赋值/普通赋值异常)";
    }

    // 6. 测试字符串拼接
    std::cout << "\n6. 测试字符串拼接:";
    MyString s7("Hello"), s8(""), s9(" World");
    MyString s10 = s8 + s7; // 空串+非空
    MyString s11 = s7 + s9; // 非空+非空
    bool concatOk = (std::string(s10.c_str()) == "Hello") && (std::string(s11.c_str()) == "Hello World");
    if (concatOk) {
        std::cout << "测试通过(空+非空:" << s10.c_str() << "，非空+非空:" << s11.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(拼接结果异常)";
    }

    // 7. 测试比较运算符
    // 注意：如果你只实现了 operator==，这里需要确保 logic 正确
    std::cout << "\n7. 测试比较运算符:";
    MyString s12("abc"), s13("abc"), s14("abd");
    // 假设你保留了 operator==，如果没有 operator!=，则需要 s12 == s13 && !(s12 == s14)
    bool cmpOk = (s12 == s13);
    // 这里为了兼容性，如果不确定是否实现了 !=，可以用 !(==) 代替
    // 如果你保留了 != 实现，则保持原样
    bool notEqOk = false;
    // 尝试编译 !=，如果报错请改为 !(s12 == s14)
    #if 1
        notEqOk = (s12 != s14);
    #else
        notEqOk = !(s12 == s14);
    #endif

    if (cmpOk && notEqOk) {
        std::cout << "测试通过(相同相等、不同不相等)";
        passCount++;
    } else {
        std::cout << "测试失败(比较逻辑异常)";
    }

    // 8. 测试子串截取
    // 【注意】如果你在优化类时没有实现 substr，这部分代码会报错。
    // 请确保 MyString.cpp 中保留了 substr 的实现。
    std::cout << "\n8. 测试子串截取:";
    MyString s15("abcdefg");
    MyString sub1 = s15.substr(2, 3);
    MyString sub2 = s15.substr(5, 10);
    MyString sub3 = s15.substr(10, 2);
    bool substrOk = (std::string(sub1.c_str()) == "cde") &&
                   (std::string(sub2.c_str()) == "fg") &&
                   (sub3.isEmpty());
    if (substrOk) {
        std::cout << "测试通过(sub1:" << sub1.c_str() << "，sub2:" << sub2.c_str() << "，sub3:空)";
        passCount++;
    } else {
        std::cout << "测试失败(子串截取异常)";
    }

    // 9. 测试字符查找
    // 【注意】确保保留了 find 实现
    std::cout << "\n9. 测试字符查找:";
    int pos1 = s15.find('d');
    int pos2 = s15.find('x');
    if (pos1 == 3 && pos2 == -1) {
        std::cout << "测试通过('d'在索引" << pos1 << "，'x'未找到)";
        passCount++;
    } else {
        std::cout << "测试失败(查找结果异常)";
    }

    // 10. 测试单字符构造与拼接
    std::cout << "\n10. 测试单字符处理:";
    MyString s16("a"), s17("b");
    MyString s18 = s16 + s17;
    bool singleOk = (s16.length() == 1) && (std::string(s18.c_str()) == "ab");
    if (singleOk) {
        std::cout << "测试通过(单字符:" << s16.c_str() << ",拼接:" << s18.c_str() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(单字符构造/拼接异常)";
    }

    // 11. 测试长字符串构造
    std::cout << "\n11. 测试长字符串构造:";
    char longStr[1001];
    for (int i = 0; i < 1000; i++) longStr[i] = 'A';
    longStr[1000] = '\0';
    MyString s19(longStr);
    if (s19.length() == 1000 && std::string(s19.c_str()).size() == 1000) {
        std::cout << "测试通过(长度:" << s19.length() << ")";
        passCount++;
    } else {
        std::cout << "测试失败(长字符串长度异常)";
    }

    // 12. 测试析构安全性
    std::cout << "\n12. 测试析构安全性(无崩溃即通过):";
    {
        MyString s20("temp");
    }
    std::cout << "测试通过(析构后无崩溃)";
    passCount++;

    // 最终统计
    std::cout << "\n\n=== 测试结束 ===" << std::endl;
    std::cout << "总测试项:" << totalCount << "，通过项:" << passCount << std::endl;
    if (passCount == totalCount) {
        std::cout << "所有功能测试通过!" << std::endl;
    } else {
        std::cout << "有" << (totalCount - passCount) << "项测试失败，请检查代码!" << std::endl;
    }
}


void TestString();

int main(){
    TestString();
    return 0;
}
