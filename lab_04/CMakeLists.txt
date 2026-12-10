cmake_minimum_required(VERSION 4.2)
project(lab_04 C)

set(CMAKE_C_STANDARD 23)

add_executable(lab_04 main.c
        tree_creation.c
        common.h
        str_stack.c
        funcs.c
        string_buffer.c
        pointer_queue.c
        tree_funcs.c
)
target_link_libraries(lab_04 PRIVATE m)
