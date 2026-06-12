#include "Friend.h"
#include <iostream>
using namespace std;

int main() {
    Friend zhangsan("张三", 20);

    printFriendInfo(zhangsan);

    FriendClass fc;
    fc.modifyFriendAge(zhangsan, 25);

    printFriendInfo(zhangsan);

    return 0;
}