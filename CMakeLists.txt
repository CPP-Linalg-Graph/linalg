cmake_minimum_required(VERSION 3.10)
project(matrix)
add_library(linalg STATIC
            source/Matrix.cpp)

target_include_directories(linalg PUBLIC include)