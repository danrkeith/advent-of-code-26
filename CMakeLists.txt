cmake_minimum_required(VERSION 4.4)
project(advent_of_code_26)

set(CMAKE_CXX_STANDARD 23)

file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/inputs DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

file(GLOB SOLUTION_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/solutions/*.h")

add_executable(advent_of_code_26 main.cpp
        input.cpp
        input.h
        ${SOLUTION_FILES}
        util.cpp
        util.h)
