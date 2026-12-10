//
// Created by happy on 26.11.2026.
//

#ifndef LAB_04_COMMON_H
#define LAB_04_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
#define EPS 1e-9

//Константы
// 1..99 - Константы
// 101..199 - Унарные функции
// 201..299 - Бинарные функции
typedef enum {
    C_E = 1, C_PI = 2,
    SIN = 101, COS = 102, TG = 103, CTG = 104,
    LN = 105, LOG = 201,
    ADD = 202, SUB = 203,
    MULT = 204, DIV = 205,
    POW = 206, DIF = 207,
    ADD_INVERSE = 106, MULT_INVERSE = 107
} func_const;

//АТД
#define STACK_EXTEND_LEN 16

typedef enum {
    MAIN_NODE = 0,
    UNARY_FUNC_NODE = 1, BINARY_FUNC_NODE = 2,
    VAR_NODE = 3, NUM_NODE = 4
} node_type;

//Tree
//Нода
struct TreeNode {
    node_type type;

    struct TreeNode *parent;
    struct TreeNode *left;
    struct TreeNode *right;

    double value;
    func_const func;
    char *var;
};
typedef struct TreeNode TreeNode;

//Древо
typedef struct {
    TreeNode *main_node;
} Tree;

//StrStack
typedef struct {
    char **arr;
    int len;
    size_t size;
} StrStack;

void strstack_init(StrStack *s);
bool strstack_empty(const StrStack *s);
bool strstack_full(const StrStack *s);
void strstack_push(StrStack *s, char *str);
char *strstack_top(const StrStack *s);
char *strstack_pop(StrStack *s);
void strstack_clear(StrStack *s);

//StringBuffer
typedef struct {
    char *string;
    int len;
    size_t size;
} StringBuffer;

void buffer_init(StringBuffer *s);
void buffer_push(StringBuffer *s, char c);
char *buffer_stop(StringBuffer *s);
void buffer_clear(StringBuffer *s);

//PointerQueue
typedef struct {
    void **arr;
    size_t len;
    size_t size;
    size_t head;
} PointerQueue;

void pqueue_init(PointerQueue *s);
bool pqueue_empty(const PointerQueue *s);
bool pqueue_full(const PointerQueue *s);
void pqueue_push(PointerQueue *s, void *c);
void *pqueue_front(const PointerQueue *s);
void *pqueue_pop(PointerQueue *s);
void pqueue_clear(PointerQueue *s);

//funcs
func_const check_string(char *s);
node_type check_node_type(char *s);
char *check_int(func_const s);
void print_tree(Tree *tree);
void tree_bypass(TreeNode *first_node,
    void (*node_f)(TreeNode *node), void (branch_f)(TreeNode *node));
void reduce_tree(Tree *tree);
bool branch_compare(TreeNode *first_node, TreeNode *second_node);

//tree_creation
void create_tree(Tree *tree, char *expression);
TreeNode *add_node(TreeNode *cur_node, char *cur_value);

//tmp
void build_addict_queue(TreeNode *first_node, double *sum,
    PointerQueue *queue_add, PointerQueue *queue_sub);

#endif //LAB_04_COMMON_H
