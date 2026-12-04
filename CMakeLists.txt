cmake_minimum_required(VERSION 4.4)
project(advent_of_code_26)

set(CMAKE_CXX_STANDARD 23)

add_executable(advent_of_code_26 main.cpp
        input.cpp
        input.h
        solutions/day_1.cpp
        solutions/day_1.h
        solutions/day_2.cpp
        solutions/day_2.h
        solutions/day_3.cpp
        solutions/day_3.h
        solutions/day_4.cpp
        solutions/day_4.h)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inputs DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
