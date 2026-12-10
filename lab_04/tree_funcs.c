#include "common.h"

void tree_bypass(TreeNode *first_node, void (*node_f)(TreeNode *node), void (branch_f)(TreeNode *node)) {
    PointerQueue queue;
    pqueue_init(&queue);

    TreeNode *cur_node = first_node;
    TreeNode *prev_node;
    while (!(cur_node->type > 2 && pqueue_empty(&queue))) {
        if (cur_node->type == 2)
            pqueue_push(&queue, cur_node->right);
        if (cur_node->type < 3) {
            prev_node = cur_node;
            node_f(prev_node);
            cur_node = cur_node->left;
        }
        else {
            prev_node = cur_node;
            node_f(prev_node);
            cur_node = (TreeNode*)pqueue_pop(&queue);
            branch_f(cur_node);
        }
        while (cur_node == NULL) cur_node = (TreeNode*)pqueue_pop(&queue);
    }
    node_f(cur_node);

    pqueue_clear(&queue);
}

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

void empty_func(TreeNode *node) {
}

void print_next_branch(TreeNode *node) {
    int k_tab = 2;
    while (node->parent->type != MAIN_NODE) {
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

void up_node(TreeNode *node, TreeNode *next_node) {
    if (node->parent->left == node)
        node->parent->left = next_node;
    else
        node->parent->right = next_node;
    next_node->parent = node->parent;
    free(node);
    node = NULL;
}

void free_node(TreeNode *node) {
    free(node);
}

void node_reduce(TreeNode *node) {
    if (node->type != BINARY_FUNC_NODE) return;
    if (node->func == MULT) {
        // Умножение на 1
        if (node->left->type == NUM_NODE && fabs(node->left->value - 1.0) < 0.00001) {
            free(node->left);
            up_node(node, node->right);
            return;
        }
        if (node->right->type == NUM_NODE && fabs(node->right->value - 1.0) < 0.00001) {
            free(node->right);
            up_node(node, node->left);
            return;
        }
        // Умножение на 0
        if (node->left->type == NUM_NODE && fabs(node->left->value) < 0.00001) {
            tree_bypass(node->right, free_node, empty_func);
            up_node(node, node->left);
            return;
        }
        if (node->right->type == NUM_NODE && fabs(node->right->value) < 0.00001) {
            tree_bypass(node->left, free_node, empty_func);
            up_node(node, node->right);
            return;
        }
    }

    if (node->func == ADD || node->func == SUB) {
        // Сумма/разность с 0
        if (node->left->type == NUM_NODE && fabs(node->left->value) < 0.00001) {
            free(node->left);
            up_node(node, node->left);
            return;
        }
        if (node->right->type == NUM_NODE && fabs(node->right->value) < 0.00001) {
            free(node->right);
            if (node->func == ADD)
                up_node(node, node->right);
            else {
                node->type = UNARY_FUNC_NODE;
                node->func = ADD_INVERSE;
            }
            return;
        }
    }

    if (node->func == DIV) {
        // Деление на 1
        if (node->left->type == NUM_NODE && fabs(node->left->value - 1.0) < 0.00001) {
            free(node->left);
            up_node(node, node->right);
            return;
        }
        // 0 Делененный на что-либо
        if (node->right->type == NUM_NODE && fabs(node->right->value) < 0.00001) {
            tree_bypass(node->left, free_node, empty_func);
            up_node(node, node->right);
            return;
        }
    }

    if (node->func == POW) {
        if (node->left->type == NUM_NODE && fabs(node->left->value) < 0.00001) {
            tree_bypass(node->right, free_node, empty_func);
            node->left->value = 1.0;
            up_node(node, node->left);
            return;
        }
        if (node->left->type == NUM_NODE && fabs(node->left->value - 1.0) < 0.00001) {
            free(node->left);
            up_node(node, node->right);
            return;
        }
        if (node->right->type == NUM_NODE && (fabs(node->right->value) < 0.00001
            || fabs(node->right->value - 1.0) < 0.00001)) {

            tree_bypass(node->left, free_node, empty_func);
            up_node(node, node->right);
            return;
        }
    }
    //Склеивание переменных
    if (node->func == ADD || node->func == SUB) {
        double count_left;
        double count_right;
        char *var;
        if (node->left->type == VAR_NODE) {
            var = node->left->var;
            count_left = 1.0;
        }
        else if (node->left->type == BINARY_FUNC_NODE && node->left->func == MULT) {
            if (node->left->left->type == VAR_NODE && node->left->right->type == NUM_NODE) {
                var = node->left->left->var;
                count_left = node->left->right->value;
            }
            else if (node->left->right->type == VAR_NODE && node->left->left->type == NUM_NODE) {
                var = node->left->right->var;
                count_left = node->left->left->value;
            }
            else return;
        }
        else
            return;

        if (node->right->type == VAR_NODE) {
            if (strcmp(var, node->right->var) == 0)
                count_right = 1.0;
            else
                return;
        }
        else if (node->right->type == BINARY_FUNC_NODE && node->right->func == MULT) {
            if (node->right->left->type == VAR_NODE && node->right->right->type == NUM_NODE) {
                if (strcmp(var, node->right->left->var) == 0)
                    count_right = node->right->right->value;
                else
                    return;
            }
            else if (node->right->right->type == VAR_NODE && node->right->left->type == NUM_NODE) {
                if (strcmp(var, node->right->right->var) == 0)
                    count_right = node->right->left->value;
                else
                    return;
            }
            else return;
        }
        else
            return;

        if (node->left->type == BINARY_FUNC_NODE) {
            tree_bypass(node->left->left, free_node, empty_func);
            tree_bypass(node->left->right, free_node, empty_func);
        }
        if (node->right->type == BINARY_FUNC_NODE) {
            tree_bypass(node->right->left, free_node, empty_func);
            tree_bypass(node->right->right, free_node, empty_func);
        }
        node->left->type = VAR_NODE;
        node->left->var = var;
        node->right->type = NUM_NODE;

        if (node->func == ADD)
            node->right->value = count_right + count_left;
        else
            node->right->value = count_right - count_left;
        node->func = MULT;
    }
}

double find_mult(TreeNode *node) {
    if (node->type == NUM_NODE) {
        TreeNode *parent = node->parent;
        if (parent->left == node) up_node(parent, parent->right);
        else up_node(parent, parent->left);
        double mult = node->value;
        free(node);
        return mult;
    }
    if (node->type == BINARY_FUNC_NODE && node->func == MULT)
        return find_mult(node->left) * find_mult(node->right);
    if (node->type == UNARY_FUNC_NODE && node->func == ADD_INVERSE)
        return -find_mult(node->left);
    return 1.0;
}

double find_addict_sum(TreeNode *node) {
    if (node->type == NUM_NODE) {
        TreeNode *parent = node->parent;
        if (parent->left == node) up_node(parent, parent->right);
        else up_node(parent, parent->left);
        double sum = node->value;
        free(node);
        return sum;
    }
    if (node->type == BINARY_FUNC_NODE && node->func == ADD)
        return find_addict_sum(node->left) + find_addict_sum(node->right);
    if (node->type == BINARY_FUNC_NODE && node->func == SUB)
        return find_addict_sum(node->right) - find_addict_sum(node->left);
    if (node->type == UNARY_FUNC_NODE && node->func == ADD_INVERSE)
        return -find_addict_sum(node->left);
    return 0.0;
}

void reduce_sum(TreeNode *node) {
    if (node->type == BINARY_FUNC_NODE && (node->parent->type != BINARY_FUNC_NODE
        || node->parent->func != ADD && node->parent->func != SUB) &&
        (node->func == ADD || node->func == SUB)) {

        TreeNode *parent = node->parent;
        int location =  parent->left == node ? 1 : 2;
        double addict_sum = find_addict_sum(node);
        if (fabs(addict_sum) < EPS) return;
        node = location == 1 ? parent->left : parent->right;
        TreeNode *add_node = create_node(BINARY_FUNC_NODE, location, parent);
        add_node->func = ADD;
        TreeNode *num_node = create_node(NUM_NODE, 1, add_node);
        num_node->value = addict_sum;
        add_node->right = node;
        node->parent = add_node;
        }
}

void reduce_mult(TreeNode *node) {
    if (node->type == BINARY_FUNC_NODE && (node->parent->type != BINARY_FUNC_NODE
        || node->parent->func != MULT) && node->func == MULT) {

        TreeNode *parent = node->parent;
        int location =  parent->left == node ? 1 : 2;
        double addict_mult = find_mult(node);
        if (fabs(addict_mult - 1.0) < EPS) return;
        node = location == 1 ? parent->left : parent->right;
        TreeNode *mult_node = create_node(BINARY_FUNC_NODE, location, parent);
        mult_node->func = MULT;
        TreeNode *num_node = create_node(NUM_NODE, 1, mult_node);
        num_node->value = addict_mult;
        mult_node->right = node;
        node->parent = mult_node;
        }
}

void build_mult_queue(TreeNode *first_node, double *mult,
    PointerQueue *queue_mult) {
    PointerQueue queue;
    pqueue_init(&queue);

    TreeNode *cur_node = first_node;
    while (cur_node->type == 2 || !pqueue_empty(&queue)) {
        if (cur_node->type == BINARY_FUNC_NODE && cur_node->func == MULT) {
            pqueue_push(&queue, cur_node->right);
            cur_node = cur_node->left;
        }
        else {
            cur_node = (TreeNode*)pqueue_pop(&queue);
        }
        while (cur_node == NULL) {
            if (pqueue_empty(&queue)) return;
            cur_node = (TreeNode*)pqueue_pop(&queue);
        }
        if ((cur_node->type != BINARY_FUNC_NODE || cur_node->func != MULT)
            && cur_node->parent->func == MULT) {
            if (cur_node->type == NUM_NODE)
                *mult *= cur_node->value;
            else if (cur_node->type == UNARY_FUNC_NODE && cur_node->func == ADD_INVERSE) {
                pqueue_push(queue_mult, cur_node->left);
                *mult *= -1.0;
                }
            }
        else
            pqueue_push(queue_mult, cur_node);
    }
    pqueue_clear(&queue);
}

void build_addict_queue(TreeNode *first_node, double *sum,
    PointerQueue *queue_add, PointerQueue *queue_sub) {
    PointerQueue queue;
    pqueue_init(&queue);

    TreeNode *cur_node = first_node;
    while (cur_node->type == 2 || !pqueue_empty(&queue)) {
        if (cur_node->type == BINARY_FUNC_NODE &&
        (cur_node->func == ADD || cur_node->func == SUB)) {
            pqueue_push(&queue, cur_node->right);
            cur_node = cur_node->left;
        }
        else {
            cur_node = (TreeNode*)pqueue_pop(&queue);
        }
        while (cur_node == NULL) {
            if (pqueue_empty(&queue)) return;
            cur_node = (TreeNode*)pqueue_pop(&queue);
        }
        if (cur_node->type != BINARY_FUNC_NODE || cur_node->func != ADD &&
            cur_node->func != SUB) {
            if (cur_node->parent->func == ADD) {
                if (cur_node->type == NUM_NODE)
                    *sum += cur_node->value;
                else if (cur_node->type == UNARY_FUNC_NODE && cur_node->func == ADD_INVERSE) {
                    pqueue_push(queue_sub, cur_node->left);
                } else pqueue_push(queue_add, cur_node);
            }
            else {
                if (cur_node->type == NUM_NODE && cur_node->parent->left == cur_node)
                    *sum -= cur_node->value;
                else if (cur_node->type == NUM_NODE) *sum += cur_node->value;
                else if (cur_node->type == UNARY_FUNC_NODE && cur_node->func == ADD_INVERSE) {
                    if (cur_node->parent->left == cur_node)
                        pqueue_push(queue_add, cur_node->left);
                    else pqueue_push(queue_sub, cur_node->left);
                }
                else if (cur_node->parent->left == cur_node)
                    pqueue_push(queue_sub, cur_node);
                else pqueue_push(queue_add, cur_node);
            }
            }
    }
    pqueue_clear(&queue);
}

bool branch_addict_compare(TreeNode *first_node, TreeNode *second_node) {
    if (first_node->type != BINARY_FUNC_NODE
        || first_node->func != ADD && first_node->func != SUB
        || second_node->type != BINARY_FUNC_NODE
        || second_node->func != ADD && second_node->func != SUB) return 0;
    while (first_node->parent->type == BINARY_FUNC_NODE
        && (first_node->parent->func == ADD || first_node->parent->func == SUB))
        first_node = first_node->parent;
    while (second_node->parent->type == BINARY_FUNC_NODE
        && (second_node->parent->func == ADD || second_node->parent->func == SUB))
        second_node = second_node->parent;

    double sum1 = 0.0;
    PointerQueue queue_add1;
    pqueue_init(&queue_add1);
    PointerQueue queue_sub1;
    pqueue_init(&queue_sub1);
    build_addict_queue(first_node, &sum1, &queue_add1, &queue_sub1);
    double sum2 = 0.0;
    PointerQueue queue_add2;
    pqueue_init(&queue_add2);
    PointerQueue queue_sub2;
    pqueue_init(&queue_sub2);
    build_addict_queue(second_node, &sum2, &queue_add2, &queue_sub2);
    printf("%lf %lf\n", sum1, sum2);
    if (fabs(sum1 - sum2) > EPS) {
        pqueue_clear(&queue_add1);
        pqueue_clear(&queue_add2);
        pqueue_clear(&queue_sub1);
        pqueue_clear(&queue_sub2);
        return false;
    }

    for (int i = 0; i < queue_add1.len; i++) {
        bool find = false;
        for (int j = 0; j < queue_add2.len; j++) {
            if (queue_add2.arr[j] != NULL &&
                branch_compare((TreeNode*)queue_add1.arr[i],
                (TreeNode*)queue_add2.arr[j])) {
                find = true;
                queue_add2.arr[j] = NULL;
                break;
                }
        }
        if (!find) {
            pqueue_clear(&queue_add1);
            pqueue_clear(&queue_add2);
            pqueue_clear(&queue_sub1);
            pqueue_clear(&queue_sub2);
            return false;
        }
    }
    for (int i = 0; i < queue_sub1.len; i++) {
        bool find = false;
        for (int j = 0; j < queue_sub2.len; j++) {
            if (queue_sub2.arr[j] != NULL &&
                branch_compare((TreeNode*)queue_sub1.arr[i],
                (TreeNode*)queue_sub2.arr[j])) {
                find = true;
                queue_sub2.arr[j] = NULL;
                break;
                }
        }
        if (!find) {
            pqueue_clear(&queue_add1);
            pqueue_clear(&queue_add2);
            pqueue_clear(&queue_sub1);
            pqueue_clear(&queue_sub2);
            return false;
        }
    }
    pqueue_clear(&queue_add1);
    pqueue_clear(&queue_add2);
    pqueue_clear(&queue_sub1);
    pqueue_clear(&queue_sub2);
    return true;
}

bool branch_mult_compare(TreeNode *first_node, TreeNode *second_node) {
    if (first_node->type != BINARY_FUNC_NODE || first_node->func != MULT
        || second_node->type != BINARY_FUNC_NODE || second_node->func != MULT) return 0;
    while (first_node->parent->type == BINARY_FUNC_NODE &&
        first_node->parent->func == MULT)
        first_node = first_node->parent;
    while (second_node->parent->type == BINARY_FUNC_NODE
        && second_node->parent->func == MULT)
        second_node = second_node->parent;

    double mult1 = 1.0;
    PointerQueue queue_mult1;
    pqueue_init(&queue_mult1);
    build_mult_queue(first_node, &mult1, &queue_mult1);
    double mult2 = 1.0;
    PointerQueue queue_mult2;
    pqueue_init(&queue_mult2);
    build_mult_queue(second_node, &mult2, &queue_mult2);
    printf("%lf %lf\n", mult1, mult2);
    if (fabs(mult1 - mult2) > EPS) {
        pqueue_clear(&queue_mult1);
        pqueue_clear(&queue_mult2);
        return false;
    }

    for (int i = 0; i < queue_mult1.len; i++) {
        bool find = false;
        for (int j = 0; j < queue_mult2.len; j++) {
            if (queue_mult2.arr[j] != NULL &&
                branch_compare((TreeNode*)queue_mult1.arr[i],
                (TreeNode*)queue_mult2.arr[j])) {
                find = true;
                queue_mult2.arr[j] = NULL;
                break;
                }
        }
        if (!find) {
            pqueue_clear(&queue_mult1);
            pqueue_clear(&queue_mult2);
            return false;
        }
    }
    pqueue_clear(&queue_mult1);
    pqueue_clear(&queue_mult2);
    return true;
}

bool branch_compare(TreeNode *first_node, TreeNode *second_node) {
    if (first_node->type != second_node->type) return false;
    if (first_node->type == NUM_NODE)
        return fabs(first_node->value - second_node->value) < EPS;
    if (first_node->type == VAR_NODE)
        return strcmp(first_node->var, second_node->var) == 0;
    if (first_node->func != second_node->func &&
        !(first_node->func == ADD && second_node->func == SUB
        || first_node->func == SUB && second_node->func == ADD))
        return false;
    if (first_node->func == ADD || first_node->func == SUB)
        return branch_addict_compare(first_node, second_node);
    return true;
}

TreeNode *branch_copy(TreeNode *node) {

}

void node_dif(TreeNode *node) {
    if (!(node->type == BINARY_FUNC_NODE && node->func == DIF))
        return;

    TreeNode *var_node = node->left;
    node = node->right;
    up_node(node->parent, node);

    if (node->type == NUM_NODE) {
        node->value = 0.0;
    }
    else if (node->type == VAR_NODE) {
        if (strcmp(var_node->var, node->var) == 0) {
            node->type = NUM_NODE;
            node->value = 1.0;
        }
        else
            node->value = 0.0;
    }
    else if (node->type == UNARY_FUNC_NODE && node->func == ADD) {
        TreeNode *left_node = malloc(sizeof(TreeNode));
        TreeNode *right_node = malloc(sizeof(TreeNode));

        left_node->type = BINARY_FUNC_NODE;
        right_node->type = BINARY_FUNC_NODE;
        left_node->func = DIF;
        right_node->func = DIF;
    }
    free(var_node);
}

void node_calculate(TreeNode *node) {
    if (node->type == BINARY_FUNC_NODE && node->left->type == NUM_NODE &&
        node->right->type == NUM_NODE) {
        double new_value;
        if (node->func == ADD) new_value = node->right->value + node->left->value;
        if (node->func == SUB) new_value = node->right->value - node->left->value;
        if (node->func == MULT) new_value = node->right->value * node->left->value;
        if (node->func == DIV) new_value = node->right->value / node->left->value;
        if (node->func == POW) new_value = pow(node->right->value, node->left->value);
        if (node->func == LOG) new_value = log(node->right->value) / log(node->left->value);

        free(node->left);
        free(node->right);
        node->type = NUM_NODE;
        node->value = new_value;
    }
    else if (node->type == UNARY_FUNC_NODE && node->left->type == NUM_NODE) {
        double new_value;
        if (node->func == SIN) new_value = sin(node->left->value);
        if (node->func == COS) new_value = cos(node->left->value);
        if (node->func == TG) new_value = tan(node->left->value);
        if (node->func == CTG) new_value = 1 / tan(node->left->value);
        if (node->func == LN) new_value = log(node->left->value);
        if (node->func == ADD_INVERSE) new_value = - node->left->value;
        if (node->func == MULT_INVERSE) new_value = 1 / node->left->value;

        free(node->left);
        node->type = NUM_NODE;
        node->value = new_value;
    }
}

void reduce_tree(Tree *tree) {
    tree_bypass(tree->main_node, node_reduce, empty_func);
    tree_bypass(tree->main_node, node_calculate, empty_func);
    tree_bypass(tree->main_node, node_calculate, empty_func);
    tree_bypass(tree->main_node, node_dif, empty_func);
    tree_bypass(tree->main_node, reduce_sum, empty_func);
    tree_bypass(tree->main_node, reduce_mult, empty_func);
}