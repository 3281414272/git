// main.cpp
// 演示：Time 类的使用 —— 在栈与堆上创建对象，数组，指针，以及接口调用

#include "Time.h"
#include <iostream>
#include <memory>

int main() {
    // 创建两个消息器
    ConsoleMessenger console;
    BufferMessenger buffer;

    std::cout << "--- Time demo: stack vs heap, arrays, pointers, interfaces ---\n";

    // 1) 栈上对象
    Time t_stack(9, 5, 7);
    t_stack.notify(&console, "Stack t_stack -> ");

    // 2) 堆上对象（裸指针示例）
    Time *t_heap = new Time(23, 59, 59);
    t_heap->notify(&console, "Heap t_heap -> ");

    // 3) 智能指针管理的堆对象
    auto t_up = std::make_unique<Time>(12, 0, 0);
    t_up->notify(&buffer, "Unique t_up -> ");

    // 4) 静态（局部）数组
    Time arr_static[2] = { Time(1,2,3), Time(4,5,6) };
    for (int i = 0; i < 2; ++i) {
        arr_static[i].notify(&console, "arr_static[i] -> ");
    }

    // 5) 动态数组（new[]）
    Time *arr_dyn = new Time[3]{ Time(7,7,7), Time(8,8,8), Time(9,9,9) };
    for (int i = 0; i < 3; ++i) {
        arr_dyn[i].notify(&console, "arr_dyn[i] -> ");
    }

    // 6) 指针数组（IMessage*）用于多态
    IMessage *messengers[2];
    messengers[0] = &console;
    messengers[1] = &buffer;

    Time now(15, 30, 45);
    for (int i = 0; i < 2; ++i) {
        now.notify(messengers[i], std::string("now via messenger[") + std::to_string(i) + "] -> ");
    }

    // 打印 buffer 中缓存的消息
    std::cout << "\nBuffer contents:\n" << buffer.getBuffer() << std::endl;

    // 比较与秒数展示
    Time a(3,0,0), b(2,59,59);
    std::cout << "\nComparisons: a=" << a.toString() << " b=" << b.toString() << std::endl;
    std::cout << "a < b ? " << (a < b ? "yes" : "no") << std::endl;
    std::cout << "a seconds=" << a.toSeconds() << " b seconds=" << b.toSeconds() << std::endl;

    // 清理堆内存
    delete t_heap;
    delete[] arr_dyn;

    std::cout << "\n--- demo end ---\n";
    return 0;
}

/*
Build and run (bash on Windows):
g++ -std=c++17 -O2 -Wall Time.cpp main.cpp -o time_demo
./time_demo
*/
