#include "common.h"

void build_mult_queue(TreeNode *node, double *mult, PointerQueue *queue_mult) {
    if (node == NULL) return;
    if (is_mult(node)) {
        build_mult_queue(node->right, mult, queue_mult);
        build_mult_queue(node->left, mult, queue_mult);
    }
    else if (is_add_inverse(node)) {
        *mult = -*mult;
        build_mult_queue(node->left, mult, queue_mult);
    }
    else if (node->type == NUM_NODE)
        *mult *= node->value;
    else
        pqueue_push(queue_mult, node);
}

static void collect_addends(TreeNode *node, int sign, double *sum,
                            PointerQueue *queue_add, PointerQueue *queue_sub) {
    if (is_sum(node)) {
        collect_addends(node->right, sign, sum, queue_add, queue_sub);
        int second_sign = node->func == SUB ? -sign : sign;
        collect_addends(node->left, second_sign, sum, queue_add, queue_sub);
    }
    else if (is_add_inverse(node))
        collect_addends(node->left, -sign, sum, queue_add, queue_sub);
    else if (node->type == NUM_NODE)
        *sum += sign * node->value;
    else
        pqueue_push(sign > 0 ? queue_add : queue_sub, node);
}

void build_addict_queue(TreeNode *first_node, double *sum,
    PointerQueue *queue_add, PointerQueue *queue_sub) {
    if (first_node != NULL)
        collect_addends(first_node, 1, sum, queue_add, queue_sub);
}
