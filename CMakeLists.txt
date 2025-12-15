cmake_minimum_required(VERSION 4.0)
project(Pointers)

set(CMAKE_CXX_STANDARD 20)

add_executable(Pointers main.cpp
        Task.h
        PartA.h
        RawTaskArray.h
        TaskManager.h
        Task.cpp
        PartA.cpp
        RawTaskArray.cpp
        TaskManager.cpp)
