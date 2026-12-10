cmake_minimum_required(VERSION 4.2)
project(task14 C)

set(CMAKE_C_STANDARD 23)

add_executable(task14 main.c
        common.h
        Euclid_alg.c
        fast_pow.c)
