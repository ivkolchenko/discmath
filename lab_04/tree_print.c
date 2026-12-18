#include "common.h"

// Прямой обход для обработчиков, которые не перестраивают дерево.
void tree_bypass(TreeNode *first_node, void (*node_f)(TreeNode *node), void (branch_f)(TreeNode *node)) {
    PointerStack stack;
    pstack_init(&stack);

    TreeNode *cur_node = first_node;
    while (cur_node != NULL || !pstack_empty(&stack)) {
        if (cur_node == NULL) {
            cur_node = pstack_pop(&stack);
            branch_f(cur_node);
        }

        node_f(cur_node);
        if (cur_node->type == BINARY_FUNC_NODE && cur_node->right != NULL &&
            !pstack_push(&stack, cur_node->right))
            break;
        cur_node = cur_node->left;
    }

    pstack_clear_storage(&stack);
}

void print_next_branch(TreeNode *node) {
    int k_tab = 2;
    while (node->parent != NULL && node->parent->type != MAIN_NODE) {
        if (node->parent->right != node)
            k_tab += 2;
        node = node->parent;
    }
    printf("\n");
    for (int i = 0; i < k_tab; i++)
        printf("\t");
    printf("|\n");
    for (int i = 0; i < k_tab; i++)
        printf("\t");
}

void print_node(TreeNode *node) {
    if (node->type != MAIN_NODE && node->parent->right != node)
        printf(" —— ");
    if (node->type == MAIN_NODE)
        printf("MAIN");
    else if (node->type == VAR_NODE)
        printf("%s\t", node->var);
    else if (node->type == NUM_NODE)
        printf("%lf", node->value);
    else
        printf("%s\t", check_int(node->func));
}

void print_tree(Tree *tree) {
    tree_bypass(tree->main_node, print_node, print_next_branch);
    printf("\n");
}

static void print_infix(const TreeNode *node) {
    if (node == NULL) return;
    switch (node->type) {
        case NUM_NODE:
            printf("%.17g", node->value);
            break;
        case VAR_NODE:
            printf("%s", node->var);
            break;
        case UNARY_FUNC_NODE:
            printf("%s(", check_int(node->func));
            print_infix(node->left);
            putchar(')');
            break;
        case BINARY_FUNC_NODE:
            putchar('(');
            print_infix(node->right);
            printf(" %s ", check_int(node->func));
            print_infix(node->left);
            putchar(')');
            break;
        case MAIN_NODE:
            print_infix(node->left);
            break;
    }
}

void print_expression(const Tree *tree) {
    print_infix(tree->main_node);
    putchar('\n');
}
