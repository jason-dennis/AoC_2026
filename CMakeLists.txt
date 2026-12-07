cmake_minimum_required(VERSION 4.1)
project(AoC)

set(CMAKE_CXX_STANDARD 26)

add_executable(AoC main.cpp
        day1/day1.cpp
        day2/day2.cpp
        day3/day3.cpp
        day3/day3.h
        day4/day4.h
        day4/day4.cpp
        day5/day5.cpp
        day5/day5.h
        day6/day6.cpp
        day6/day6.h)
include_directories(day1 day2 day3 day4 day5 day6)