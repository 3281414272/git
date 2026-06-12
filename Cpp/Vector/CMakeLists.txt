cmake_minimum_required(VERSION 4.0)
project(Vector)

set(CMAKE_CXX_STANDARD 17)

add_executable(Vector main.cpp
        Vector.h
        Vector.cpp
        Complex.cpp
        Complex.h)
