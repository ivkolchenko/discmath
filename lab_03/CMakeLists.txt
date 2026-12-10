cmake_minimum_required(VERSION 4.2)
project(lab_03 C)

set(CMAKE_C_STANDARD 23)

add_executable(lab_03 main.c
        funcs.c
        common.h
        task48.c
        task49.c)
target_link_libraries(lab_03 PRIVATE m)
