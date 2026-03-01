cmake_minimum_required(VERSION 4.1)
project(ProcessThingy)

set(CMAKE_CXX_STANDARD 26)

add_library(ProcessThingy SHARED
        src/dllmain.cpp
        src/executable_runner.cpp
        src/executable_runner.hpp)