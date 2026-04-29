cmake_minimum_required(VERSION 4.1)
project(Snake C)

set(CMAKE_C_STANDARD 11)

add_executable(Snake main.c
        HashCode.h
        Object.h)
