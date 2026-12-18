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
#include <stdint.h>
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

typedef enum {
    CALC_OK,
    CALC_MISSING_VARIABLE,
    CALC_DIVISION_BY_ZERO,
    CALC_DIF_ERROR,
} ResultStatus;

typedef struct {
    ResultStatus status;
    double value;
} CalcResult;

//Префиксное древо
typedef struct VariableTrieNode VariableTrieNode;

typedef struct {
    VariableTrieNode *root;
} VariableTrie;

// Пустое префиксное дерево создаётся как VariableTrie variables = {0}.
bool variable_trie_set(VariableTrie *trie, const char *name, double value);
// Поиск по полному имени. Записывает value только при наличии значения.
bool variable_trie_get(const VariableTrie *trie, const char *name, double *value);
void variable_trie_clear(VariableTrie *trie);


//StrStack
typedef struct {
    void **arr;
    size_t len;
    size_t size;
} PointerStack;

void pstack_init(PointerStack *s);
bool pstack_empty(const PointerStack *s);
bool pstack_full(const PointerStack *s);
bool pstack_push(PointerStack *s, void *str);
void *pstack_top(const PointerStack *s);
void *pstack_pop(PointerStack *s);
void pstack_clear(PointerStack *s);
void pstack_clear_storage(PointerStack *s);

//StringBuffer
typedef struct {
    char *string;
    size_t len;
    size_t size;
} StringBuffer;

void buffer_init(StringBuffer *s);
bool buffer_push(StringBuffer *s, char c);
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

// Токены выражения.
func_const check_string(const char *s);
node_type check_node_type(char *s);
char *check_int(func_const s);

// Построение дерева.
void create_tree(Tree *tree, char *expression);
TreeNode *add_node(TreeNode *cur_node, char *cur_value);

// Обход и операции над деревом.
void print_tree(Tree *tree);
void print_expression(const Tree *tree);
void tree_bypass(TreeNode *first_node,
    void (*node_f)(TreeNode *node), void (branch_f)(TreeNode *node));
void reduce_tree(Tree *tree);
// NULL в variables означает пустой набор. Поле value доступно при TREE_EVAL_OK.
CalcResult calculate_tree(const Tree *tree, const VariableTrie *variables);
bool differentiate_tree(Tree *tree, const char *variable);
// Освобождает все узлы и имена переменных и обнуляет корень.
void free_tree(Tree *tree);
bool branch_compare(TreeNode *first_node, TreeNode *second_node);

// Разбор цепочки сложения и вычитания.
void build_addict_queue(TreeNode *first_node, double *sum,
    PointerQueue *queue_add, PointerQueue *queue_sub);

double Lopital_zero(Tree *tree, char *var);

PointerStack postfix_form_transformation(const char *expression);

// Операции с узлами.
TreeNode *create_node(node_type type, int location, TreeNode *parent);
void free_node(TreeNode *node);
void free_branch(TreeNode *node);
TreeNode *branch_copy(const TreeNode *node);
TreeNode **parent_link(TreeNode *node);
void up_node(TreeNode *node, TreeNode *next_node);
void set_node_number(TreeNode *node, double value);
TreeNode *create_number_operation(func_const func, double value);
void attach_number_operation(TreeNode **branch, TreeNode *operation);

static inline bool is_number(const TreeNode *node, double value) {
    return node->type == NUM_NODE && node->value == value;
}

static inline bool is_sum(const TreeNode *node) {
    return node->type == BINARY_FUNC_NODE && (node->func == ADD || node->func == SUB);
}

static inline bool is_product(const TreeNode *node) {
    return node->type == BINARY_FUNC_NODE && node->func == MULT;
}

static inline bool is_negation(const TreeNode *node) {
    return node->type == UNARY_FUNC_NODE && node->func == ADD_INVERSE;
}

// Вычисление и локальное упрощение.
ResultStatus calculate_operation(node_type type, func_const func, double first, double second, double *result);
bool node_calculate_reduce(TreeNode *node);
TreeNode *differentiate_branch(const TreeNode *node, const char *variable);
bool node_dif(TreeNode *node);
bool simplify_node(TreeNode **branch);

// Сбор и упрощение цепочек.
void build_mult_queue(TreeNode *node, double *mult, PointerQueue *queue_mult);
bool merge_chain(TreeNode *node, bool product);
bool reduce_sum(TreeNode *node);
bool reduce_mult(TreeNode *node);

#endif //LAB_04_COMMON_H
