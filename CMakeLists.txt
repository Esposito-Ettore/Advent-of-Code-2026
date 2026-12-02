cmake_minimum_required(VERSION 3.16)
project(advent_of_code LANGUAGES CXX)

# Use a recent standard - adjust if needed
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add libs/ as an include directory so you can #include "day01.hpp" directly
include_directories(libs)

# Collect all day source files in libs/
file(GLOB DAY_SOURCES libs/day*.cpp)

add_executable(aoc src/main.cpp ${DAY_SOURCES})