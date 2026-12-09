cmake_minimum_required(VERSION 3.31)
project(advent_2026)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB DAY_SRC_FILES src/day*.cpp)


add_executable(advent_2026 src/day03.cpp
        src/util.cpp
        ${DAY_SRC_FILES}
        src/main.cpp)
target_include_directories(advent_2026 PRIVATE include)
