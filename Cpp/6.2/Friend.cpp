#include "Friend.h"
#include <iostream>
using namespace std;

Friend::Friend(string n, int a) : name(n), age(a) {}

void printFriendInfo(Friend& f) {
    cout << "姓名：" << f.name << "，年龄：" << f.age << endl;
}

void FriendClass::modifyFriendAge(Friend& f, int newAge) {
    f.age = newAge;
    cout << "年龄已更改为：" << f.age << endl;
}