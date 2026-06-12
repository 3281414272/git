#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <exception>
#include <string>

// 越界访问异常
class OutOfBoundsException : public std::exception {
private:
    std::string message;
public:
    OutOfBoundsException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// 内存分配异常
class MemoryAllocationException : public std::exception {
private:
    std::string message;
public:
    MemoryAllocationException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// 空指针异常
class NullptrException : public std::exception {
private:
    std::string message;
public:
    NullptrException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif