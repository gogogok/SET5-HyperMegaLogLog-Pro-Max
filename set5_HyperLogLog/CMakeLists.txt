cmake_minimum_required(VERSION 4.0)
project(set5_HyperLogLog)

set(CMAKE_CXX_STANDARD 20)

add_executable(set5_HyperLogLog main.cpp
        RandomStreamGen.cpp
        HashFuncGen.cpp
        HyperLogLog.cpp
        TestB.cpp
        HyperLogLogplus.cpp
        HashFuncGen64.cpp)
