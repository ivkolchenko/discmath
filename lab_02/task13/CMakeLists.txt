cmake_minimum_required(VERSION 4.2)
project(task13 C)

set(CMAKE_C_STANDARD 23)

add_executable(task13 main.c
        common.h
        poly_opearations.c
        funcs.c)
