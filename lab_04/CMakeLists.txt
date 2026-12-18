cmake_minimum_required(VERSION 4.2)
project(lab_04 C)

set(CMAKE_C_STANDARD 23)

add_executable(lab_04 main.c
        common.h
        expression_tokens.c
        postfix.c
        tree_creation.c
        tree_nodes.c
        tree_print.c
        tree_calculate.c
        variable_trie.c
        tree_differentiate.c
        tree_collect.c
        tree_compare.c
        tree_combine.c
        tree_reduce_chains.c
        tree_reduce.c
        pointer_queue.c
        pointer_stack.c
        string_buffer.c
)
target_link_libraries(lab_04 PRIVATE m)
