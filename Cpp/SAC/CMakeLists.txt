cmake_minimum_required(VERSION 4.0)
project(SAC)

set(CMAKE_CXX_STANDARD 17)

add_executable(SAC main.cpp
        utils.h
        utils.cpp
        mlp.h
        mlp.cpp
        replay.h
        replay.cpp
        sac.h
        sac.cpp)
