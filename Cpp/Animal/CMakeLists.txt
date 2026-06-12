cmake_minimum_required(VERSION 4.0)
project(Animal)

set(CMAKE_CXX_STANDARD 17)

add_executable(Animal main.cpp
        Animal.cpp
        Dog.cpp
        Dog.h
        Animal.h
        Owner.cpp
        Owner.h)
