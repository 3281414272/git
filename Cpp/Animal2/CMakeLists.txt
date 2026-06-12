cmake_minimum_required(VERSION 4.0)
project(Animal2)

set(CMAKE_CXX_STANDARD 17)

add_executable(Animal2 main.cpp
        Animal.cpp
        Animal.h)
