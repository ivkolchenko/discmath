#include "common.h"

TreeNode *create_node(node_type type, int location, TreeNode *parent) {
    TreeNode *new_node = (void*)malloc(sizeof(TreeNode));
    if (new_node == NULL) return NULL;
    new_node->type = type;
    new_node->right = NULL;
    new_node->left = NULL;
    if (location == 1) {
        new_node->parent = parent;
        parent->left = new_node;
    }
    else if (location == 2) {
        new_node->parent = parent;
        parent->right = new_node;
    }
    else
        new_node->parent = NULL;
    return new_node;
}

void free_node(TreeNode *node) {
    if (node->type == VAR_NODE)
        free(node->var);
    free(node);
}

void free_branch(TreeNode *node) {
    if (node == NULL) return;
    // Удаляем листья снизу вверх, пока не вернёмся к родителю ветви.
    TreeNode *boundary = node->parent;
    while (node != boundary) {
        if (node->left != NULL) {
            node = node->left;
        }
        else if (node->right != NULL) {
            node = node->right;
        }
        else {
            TreeNode *parent = node->parent;
            if (parent != boundary) {
                if (parent->left == node)
                    parent->left = NULL;
                else
                    parent->right = NULL;
            }
            free_node(node);
            node = parent;
        }
    }
}

TreeNode **parent_link(TreeNode *node) {
    return node->parent->left == node ? &node->parent->left : &node->parent->right;
}

void up_node(TreeNode *node, TreeNode *next_node) {
    free_branch(next_node == node->left ? node->right : node->left);
    *parent_link(node) = next_node;
    next_node->parent = node->parent;
    free_node(node);
}

void set_node_number(TreeNode *node, double value) {
    if (node->type == VAR_NODE)
        free(node->var);
    free_branch(node->left);
    free_branch(node->right);
    node->left = NULL;
    node->right = NULL;
    node->var = NULL;
    node->type = NUM_NODE;
    node->value = value;
}

TreeNode *create_number_operation(func_const func, double value) {
    TreeNode *operation = create_node(BINARY_FUNC_NODE, 0, NULL);
    if (operation == NULL) return NULL;
    TreeNode *number = create_node(NUM_NODE, 1, operation);
    if (number == NULL) {
        free_node(operation);
        return NULL;
    }
    number->value = value;
    operation->func = func;
    return operation;
}

void attach_number_operation(TreeNode **branch, TreeNode *operation) {
    operation->right = *branch;
    operation->parent = operation->right->parent;
    operation->right->parent = operation;
    *branch = operation;
}

TreeNode *branch_copy(const TreeNode *node) {
    if (node == NULL) return NULL;

    TreeNode *copy = create_node(node->type, 0, NULL);
    if (copy == NULL) return NULL;
    if (node->type == VAR_NODE) {
        size_t length = strlen(node->var) + 1;
        copy->var = malloc(length);
        if (copy->var == NULL) {
            free_node(copy);
            return NULL;
        }
        memcpy(copy->var, node->var, length);
    }
    else if (node->type == NUM_NODE)
        copy->value = node->value;
    else if (node->type == UNARY_FUNC_NODE || node->type == BINARY_FUNC_NODE)
        copy->func = node->func;

    if (node->left != NULL) {
        copy->left = branch_copy(node->left);
        if (copy->left == NULL) {
            free_branch(copy);
            return NULL;
        }
        copy->left->parent = copy;
    }
    if (node->right != NULL) {
        copy->right = branch_copy(node->right);
        if (copy->right == NULL) {
            free_branch(copy);
            return NULL;
        }
        copy->right->parent = copy;
    }
    return copy;
}

void free_tree(Tree *tree) {
    if (tree == NULL) return;
    TreeNode *root = tree->main_node;
    tree->main_node = NULL;
    free_branch(root);
}
