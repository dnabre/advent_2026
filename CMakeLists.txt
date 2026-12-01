cmake_minimum_required(VERSION 4.4)
project(advent_2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(advent_2026 src/main.cpp
        include/main.h
        include/input_files.h)
target_include_directories(advent_2026 PRIVATE include)
