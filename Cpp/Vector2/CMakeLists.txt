cmake_minimum_required(VERSION 4.0)
project(Vector2)

set(CMAKE_CXX_STANDARD 17)

add_executable(Vector2 main.cpp
        Vector.cpp
        Vector.h
        String.h
        String.cpp
        Exception.h)
