#include "common.h"

static bool equal_values(double first, double second) {
    return first == second || fabs(first - second) < EPS;
}

static bool match_branches(PointerQueue *first, PointerQueue *second) {
    if (first->len != second->len) return false;

    while (!pqueue_empty(first)) {
        TreeNode *node = pqueue_pop(first);
        size_t match;
        for (match = 0; match < second->len; match++) {
            size_t index = (second->head + match) % second->size;
            if (second->arr[index] != NULL && branch_compare(node, second->arr[index])) {
                second->arr[index] = NULL;
                break;
            }
        }
        if (match == second->len) return false;
    }
    return true;
}

bool branch_addict_compare(TreeNode *first_node, TreeNode *second_node) {
    if (!is_sum(first_node) || !is_sum(second_node)) return false;

    double sum1 = 0.0;
    double sum2 = 0.0;
    PointerQueue add1, add2, sub1, sub2;
    pqueue_init(&add1);
    pqueue_init(&add2);
    pqueue_init(&sub1);
    pqueue_init(&sub2);
    build_addict_queue(first_node, &sum1, &add1, &sub1);
    build_addict_queue(second_node, &sum2, &add2, &sub2);

    bool equal = equal_values(sum1, sum2) && match_branches(&add1, &add2) &&
                 match_branches(&sub1, &sub2);
    pqueue_clear(&add1);
    pqueue_clear(&add2);
    pqueue_clear(&sub1);
    pqueue_clear(&sub2);
    return equal;
}

bool branch_mult_compare(TreeNode *first_node, TreeNode *second_node) {
    if (!is_product(first_node) || !is_product(second_node)) return false;

    double mult1 = 1.0;
    double mult2 = 1.0;
    PointerQueue factors1, factors2;
    pqueue_init(&factors1);
    pqueue_init(&factors2);
    build_mult_queue(first_node, &mult1, &factors1);
    build_mult_queue(second_node, &mult2, &factors2);

    bool equal = equal_values(mult1, mult2) && match_branches(&factors1, &factors2);
    pqueue_clear(&factors1);
    pqueue_clear(&factors2);
    return equal;
}

bool branch_compare(TreeNode *first_node, TreeNode *second_node) {
    if (first_node == NULL || second_node == NULL)
        return first_node == second_node;
    if (first_node->type != second_node->type) return false;
    if (first_node->type == NUM_NODE)
        return equal_values(first_node->value, second_node->value);
    if (first_node->type == VAR_NODE)
        return strcmp(first_node->var, second_node->var) == 0;
    if (is_sum(first_node) && is_sum(second_node))
        return branch_addict_compare(first_node, second_node);
    if (is_product(first_node) && is_product(second_node))
        return branch_mult_compare(first_node, second_node);
    if (first_node->type != MAIN_NODE && first_node->func != second_node->func)
        return false;
    return branch_compare(first_node->left, second_node->left) &&
           branch_compare(first_node->right, second_node->right);
}
