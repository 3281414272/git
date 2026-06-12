#ifndef MYSTRING_H
#define MYSTRING_H

#include <iostream>
#include <string>

class Mystring {
private:
    std::string str;
public:
    Mystring(const std::string& s = "") : str(s) {
        std::cout << "Mystring 构造：" << str << std::endl;
    }

    Mystring(const Mystring& other) : str(other.str) {
        std::cout << "Mystring 拷贝构造：" << str << std::endl;
    }

    ~Mystring() {
        std::cout << "Mystring 析构：" << str << std::endl;
    }

    std::string getStr() const { return str; }
};

#endif // MYSTRING_H