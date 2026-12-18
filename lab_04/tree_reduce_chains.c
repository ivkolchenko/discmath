#include "common.h"

static double find_mult(TreeNode *node, size_t *count) {
    if (node->type == NUM_NODE) {
        double value = node->value;
        if (count != NULL) ++*count;
        else node->value = 1.0;
        return value;
    }
    if (is_product(node)) {
        double first = find_mult(node->right, count);
        double second = find_mult(node->left, count);
        if (count == NULL) simplify_node(parent_link(node));
        return first * second;
    }
    if (is_negation(node)) {
        double factor = find_mult(node->left, count);
        if (count != NULL) ++*count;
        else up_node(node, node->left);
        return -factor;
    }
    return 1.0;
}

static double find_addict_sum(TreeNode *node, size_t *count) {
    if (node->type == NUM_NODE) {
        double value = node->value;
        if (count != NULL) ++*count;
        else node->value = 0.0;
        return value;
    }
    if (is_sum(node)) {
        bool subtract = node->func == SUB;
        double first = find_addict_sum(node->right, count);
        double second = find_addict_sum(node->left, count);
        if (count == NULL) simplify_node(parent_link(node));
        return subtract ? first - second : first + second;
    }
    if (is_negation(node)) {
        double sum = find_addict_sum(node->left, count);
        if (count == NULL) simplify_node(parent_link(node));
        return -sum;
    }
    return 0.0;
}

static bool reduce_constants(TreeNode *node, func_const func, double identity,
                             double (*find_value)(TreeNode *, size_t *)) {
    // Сначала проверяем результат и выделяем узлы, затем извлекаем константы.
    size_t count = 0;
    double value = find_value(node, &count);
    if (count == 0 || !isfinite(value)) return false;
    if (count == 1 && value != identity && node->func == func && is_number(node->left, value))
        return false;

    TreeNode **branch = parent_link(node);
    TreeNode *operation = NULL;
    if (value != identity) {
        operation = create_number_operation(func, value);
        if (operation == NULL) return false;
    }

    find_value(node, NULL);
    if (operation != NULL) {
        attach_number_operation(branch, operation);
        simplify_node(branch);
    }
    return true;
}

bool reduce_sum(TreeNode *node) {
    if (!is_sum(node) || node->parent == NULL || is_sum(node->parent)) return false;
    bool merged = merge_chain(node, false);
    return reduce_constants(node, ADD, 0.0, find_addict_sum) || merged;
}

bool reduce_mult(TreeNode *node) {
    if (!is_product(node) || node->parent == NULL || is_product(node->parent)) return false;
    bool merged = merge_chain(node, true);
    return reduce_constants(node, MULT, 1.0, find_mult) || merged;
}
