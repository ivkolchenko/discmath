#include "common.h"

static bool node_reduce(TreeNode *node) {
    if (is_negation(node) && node->left != NULL && is_negation(node->left) &&
        node->left->left != NULL) {
        up_node(node->left, node->left->left);
        up_node(node, node->left);
        return true;
    }
    if (node->type != BINARY_FUNC_NODE || node->left == NULL || node->right == NULL)
        return false;

    // Из ОПЗ операнды добавляются в дерево в обратном порядке.
    TreeNode *first = node->right;
    TreeNode *second = node->left;
    switch (node->func) {
        case MULT:
            if (is_number(first, 0.0) || is_number(second, 0.0))
                set_node_number(node, 0.0);
            else if (is_number(first, 1.0))
                up_node(node, second);
            else if (is_number(second, 1.0))
                up_node(node, first);
            else return false;
            return true;
        case DIV:
            if (!is_number(second, 1.0)) return false;
            up_node(node, first);
            return true;
        case POW:
            if (is_number(second, 0.0) || is_number(first, 1.0))
                set_node_number(node, 1.0);
            else if (is_number(second, 1.0))
                up_node(node, first);
            else return false;
            return true;
        case ADD:
        case SUB:
            if (is_number(second, 0.0)) {
                up_node(node, first);
                return true;
            }
            if (is_number(first, 0.0)) {
                if (node->func == ADD)
                    up_node(node, second);
                else {
                    free_node(first);
                    node->right = NULL;
                    node->type = UNARY_FUNC_NODE;
                    node->func = ADD_INVERSE;
                }
                return true;
            }
            if (is_negation(second) && second->left != NULL) {
                node->func = node->func == ADD ? SUB : ADD;
                up_node(second, second->left);
                return true;
            }
            return false;
        default:
            return false;
    }
}

bool simplify_node(TreeNode **branch) {
    bool changed = false;
    for (;;) {
        if (node_calculate_reduce(*branch)) return true;
        if (!node_reduce(*branch)) return changed;
        changed = true;
    }
}

static bool reduce_branch(TreeNode **branch) {
    TreeNode *node = *branch;
    if (node == NULL) return false;

    bool changed_left = reduce_branch(&node->left);
    bool changed_right = reduce_branch(&node->right);
    bool differentiated = node_dif(node);
    bool changed_here = simplify_node(branch);

    // node_reduce может заменить текущий узел через указатель родителя.
    node = *branch;
    bool collected = is_sum(node) ? reduce_sum(node) : reduce_mult(node);
    return changed_left || changed_right || differentiated || changed_here || collected;
}

void reduce_tree(Tree *tree) {
    while (reduce_branch(&tree->main_node));
}
