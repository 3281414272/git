cmake_minimum_required(VERSION 4.0)
project(Animal3)

set(CMAKE_CXX_STANDARD 17)

add_executable(Animal3 main.cpp
        Animal.cpp
        Animal.h
        Dog.h
        Dog.cpp
        Owner.h
        Owner.cpp
        Cat.h
        Cat.cpp)
