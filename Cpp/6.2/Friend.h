#ifndef FRIEND_H
#define FRIEND_H

#include <string>

class FriendClass;

class Friend {
private:
    std::string name;
    int age;

public:
    Friend(std::string n, int a);

    friend void printFriendInfo(Friend& f);

    friend class FriendClass;
};


class FriendClass {
public:
    void modifyFriendAge(Friend& f, int newAge);
};

#endif