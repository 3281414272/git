cmake_minimum_required(VERSION 4.0)
project(MyString)

set(CMAKE_CXX_STANDARD 14)

add_executable(MyString main.cpp
        MyString.cpp
        MyString.h)
