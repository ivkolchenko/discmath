#include "common.h"

TreeNode *find_node(TreeNode *cur_node) {
    while (!(cur_node->type < 3 && cur_node->left == NULL ||
        cur_node->type == BINARY_FUNC_NODE && cur_node->right == NULL)) {
        cur_node = cur_node->parent;
    }
    return cur_node;
}

TreeNode *add_node(TreeNode *cur_node, char *cur_value) {
    node_type type = check_node_type(cur_value);
    TreeNode *new_node = malloc(sizeof(TreeNode));
    if (new_node == NULL)
        return NULL;

    new_node->type = type;
    new_node->left = NULL;
    new_node->right = NULL;
    cur_node = find_node(cur_node);
    if (cur_node->left == NULL)
        cur_node->left = new_node;
    else
        cur_node->right = new_node;
    new_node->parent = cur_node;

    if (type == NUM_NODE) {
        if (strcmp(cur_value, "c_pi") == 0)
            new_node->value = M_PI;
        else if (strcmp(cur_value, "c_e") == 0)
            new_node->value = M_E;
        else
            new_node->value = atof(cur_value);
        free(cur_value);
    }
    else if (type == UNARY_FUNC_NODE || type == BINARY_FUNC_NODE) {
        new_node->func = check_string(cur_value);
        free(cur_value);
    }
    else
        new_node->var = cur_value;
    return new_node;
}


static bool valid_postfix(const PointerStack *postfix) {
    size_t operands = 0;
    for (size_t i = 0; i < postfix->len; i++) {
        node_type type = check_node_type(postfix->arr[i]);
        if (type == BINARY_FUNC_NODE) {
            if (operands < 2) return false;
            operands--;
        }
        else if (type == UNARY_FUNC_NODE) {
            if (operands == 0) return false;
        }
        else
            operands++;
    }
    return operands == 1;
}

void create_tree(Tree *tree, char *expression) {
    PointerStack postfix_stack = postfix_form_transformation(expression);
    tree->main_node = NULL;
    if (!valid_postfix(&postfix_stack)) {
        pstack_clear(&postfix_stack);
        return;
    }
    TreeNode *main_node = calloc(1, sizeof(TreeNode));
    tree->main_node = main_node;
    if (main_node == NULL) {
        pstack_clear(&postfix_stack);
        return;
    }
    main_node->type = MAIN_NODE;
    TreeNode *cur_node = main_node;

    while (!pstack_empty(&postfix_stack)) {
        char *cur_value = pstack_pop(&postfix_stack);
        cur_node = add_node(cur_node, cur_value);
        if (cur_node == NULL) {
            free(cur_value);
            free_tree(tree);
            break;
        }
    }
    pstack_clear(&postfix_stack);
}
