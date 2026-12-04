cmake_minimum_required(VERSION 4.1)
project(AoC)

set(CMAKE_CXX_STANDARD 26)

add_executable(AoC main.cpp
        day1/day1.cpp
        day2/day2.cpp
        day3/day3.cpp
        day3/day3.h)
include_directories(day1 day2 day3)