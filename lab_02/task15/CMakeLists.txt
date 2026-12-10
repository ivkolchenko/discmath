cmake_minimum_required(VERSION 4.2)
project(task15 C)

set(CMAKE_C_STANDARD 23)

add_executable(task15 main.c
        funcs.c
        common.h)
target_link_libraries(task15 PRIVATE m)
