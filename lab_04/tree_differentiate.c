#include "common.h"

static TreeNode *number(double value) {
    TreeNode *node = create_node(NUM_NODE, 0, NULL);
    if (node != NULL) node->value = value;
    return node;
}

// Конструкторы принимают владение переданными ветвями даже при ошибке.
static TreeNode *unary(func_const func, TreeNode *argument) {
    if (argument == NULL) return NULL;
    TreeNode *node = create_node(UNARY_FUNC_NODE, 0, NULL);
    if (node == NULL) {
        free_branch(argument);
        return NULL;
    }
    node->func = func;
    node->left = argument;
    argument->parent = node;
    return node;
}

static TreeNode *binary(func_const func, TreeNode *first, TreeNode *second) {
    TreeNode *node = first != NULL && second != NULL ? create_node(BINARY_FUNC_NODE, 0, NULL) : NULL;
    if (node == NULL) {
        free_branch(first);
        free_branch(second);
        return NULL;
    }
    node->func = func;
    node->right = first;
    node->left = second;
    first->parent = node;
    second->parent = node;
    return node;
}

static TreeNode *square(TreeNode *argument) {
    return binary(POW, argument, number(2.0));
}

static TreeNode *differentiate_unary(const TreeNode *node, const char *variable) {
    const TreeNode *argument = node->left;
    TreeNode *derivative = differentiate_branch(argument, variable);
    if (derivative == NULL || is_number(derivative, 0.0)) return derivative;

    switch (node->func) {
        case SIN:
            return binary(MULT, unary(COS, branch_copy(argument)), derivative);
        case COS:
            return unary(ADD_INVERSE, binary(MULT, unary(SIN, branch_copy(argument)), derivative));
        case TG:
            return binary(DIV, derivative, square(unary(COS, branch_copy(argument))));
        case CTG:
            return unary(ADD_INVERSE, binary(DIV, derivative, square(unary(SIN, branch_copy(argument)))));
        case LN:
            return binary(DIV, derivative, branch_copy(argument));
        case ADD_INVERSE:
            return unary(ADD_INVERSE, derivative);
        case MULT_INVERSE:
            return unary(ADD_INVERSE, binary(DIV, derivative, square(branch_copy(argument))));
        default:
            free_branch(derivative);
            return NULL;
    }
}

static TreeNode *differentiate_power(const TreeNode *base, const TreeNode *exponent,
                                     TreeNode *base_derivative, TreeNode *exponent_derivative) {
    if (is_number(exponent_derivative, 0.0)) {
        free_branch(exponent_derivative);
        TreeNode *lower_exponent = binary(SUB, branch_copy(exponent), number(1.0));
        TreeNode *power = binary(POW, branch_copy(base), lower_exponent);
        return binary(MULT, binary(MULT, branch_copy(exponent), power), base_derivative);
    }

    if (base->type == NUM_NODE && base->value <= 0.0) {
        free_branch(base_derivative);
        free_branch(exponent_derivative);
        // На интервалах с положительным показателем 0 в этой степени постоянно.
        return base->value == 0.0 ? number(0.0) : NULL;
    }

    TreeNode *power = binary(POW, branch_copy(base), branch_copy(exponent));
    TreeNode *log_term = binary(MULT, exponent_derivative, unary(LN, branch_copy(base)));
    if (is_number(base_derivative, 0.0)) {
        free_branch(base_derivative);
        return binary(MULT, power, log_term);
    }
    TreeNode *base_term = binary(MULT, branch_copy(exponent), binary(DIV, base_derivative, branch_copy(base)));
    return binary(MULT, power, binary(ADD, log_term, base_term));
}

static TreeNode *differentiate_binary(const TreeNode *node, const char *variable) {
    const TreeNode *first = node->right;
    const TreeNode *second = node->left;
    if (node->func == DIV && is_number(second, 0.0)) return NULL;
    if (node->func == LOG) {
        if (is_number(second, 1.0)) return NULL;
        // Логарифм первого операнда по основанию второго.
        TreeNode *quotient = binary(DIV, unary(LN, branch_copy(first)), unary(LN, branch_copy(second)));
        if (quotient == NULL) return NULL;
        TreeNode *derivative = differentiate_branch(quotient, variable);
        free_branch(quotient);
        return derivative;
    }
    if (node->func == DIF) {
        if (second->type != VAR_NODE) return NULL;
        TreeNode *inner = differentiate_branch(first, second->var);
        TreeNode *derivative = differentiate_branch(inner, variable);
        free_branch(inner);
        return derivative;
    }

    TreeNode *first_derivative = differentiate_branch(first, variable);
    TreeNode *second_derivative = differentiate_branch(second, variable);
    if (first_derivative == NULL || second_derivative == NULL) {
        free_branch(first_derivative);
        free_branch(second_derivative);
        return NULL;
    }
    bool first_constant = is_number(first_derivative, 0.0);
    bool second_constant = is_number(second_derivative, 0.0);
    if (first_constant && second_constant) {
        free_branch(second_derivative);
        return first_derivative;
    }

    switch (node->func) {
        case ADD:
        case SUB:
            return binary(node->func, first_derivative, second_derivative);
        case MULT:
            if (first_constant) {
                free_branch(first_derivative);
                return binary(MULT, branch_copy(first), second_derivative);
            }
            if (second_constant) {
                free_branch(second_derivative);
                return binary(MULT, first_derivative, branch_copy(second));
            }
            return binary(ADD, binary(MULT, first_derivative, branch_copy(second)),
                               binary(MULT, branch_copy(first), second_derivative));
        case DIV:
            if (second_constant) {
                free_branch(second_derivative);
                return binary(DIV, first_derivative, branch_copy(second));
            }
            return binary(DIV, binary(SUB, binary(MULT, first_derivative, branch_copy(second)),
                                           binary(MULT, branch_copy(first), second_derivative)),
                               square(branch_copy(second)));
        case POW:
            return differentiate_power(first, second, first_derivative, second_derivative);
        default:
            free_branch(first_derivative);
            free_branch(second_derivative);
            return NULL;
    }
}

TreeNode *differentiate_branch(const TreeNode *node, const char *variable) {
    if (node == NULL) return NULL;
    if (node->type == NUM_NODE) return isfinite(node->value) ? number(0.0) : NULL;
    if (node->type == VAR_NODE) return number(strcmp(node->var, variable) == 0 ? 1.0 : 0.0);
    if (node->left == NULL || (node->type == BINARY_FUNC_NODE && node->right == NULL))
        return NULL;

    // Проверяем числовую операцию, прежде чем считать её константой.
    if (node->left->type == NUM_NODE &&
        (node->type == UNARY_FUNC_NODE || (node->type == BINARY_FUNC_NODE && node->right->type == NUM_NODE))) {
        TreeNode *constant = branch_copy(node);
        if (constant == NULL) return NULL;
        if (!node_calculate_reduce(constant)) {
            free_branch(constant);
            return NULL;
        }
        constant->value = 0.0;
        return constant;
    }
    if (node->type == UNARY_FUNC_NODE)
        return differentiate_unary(node, variable);
    if (node->type == BINARY_FUNC_NODE)
        return differentiate_binary(node, variable);
    return NULL;
}

static void replace_branch(TreeNode **branch, TreeNode *derivative) {
    TreeNode *previous = *branch;
    derivative->parent = previous->parent;
    *branch = derivative;
    free_branch(previous);
}

bool node_dif(TreeNode *node) {
    if (node->type != BINARY_FUNC_NODE || node->func != DIF || node->parent == NULL ||
        node->left == NULL || node->left->type != VAR_NODE || node->right == NULL)
        return false;
    TreeNode *derivative = differentiate_branch(node->right, node->left->var);
    if (derivative == NULL) return false;
    replace_branch(parent_link(node), derivative);
    return true;
}

static bool is_variable_name(const char *name) {
    if (name == NULL || (*name != '_' && !isalpha((unsigned char)*name))) return false;
    bool has_letter = false;
    for (const unsigned char *character = (const unsigned char *)name; *character; character++) {
        if (!isalnum(*character) && *character != '_') return false;
        if (isalpha(*character)) has_letter = true;
    }
    return has_letter && check_string(name) == 0;
}

bool simple_dif(Tree *tree, const char *variable) {
    Tree source = {branch_copy(tree->main_node)};
    if (source.main_node == NULL) return false;
    reduce_tree(&source);
    double t = source.main_node->left->left->left->value;
    TreeNode *u = tree->main_node->left->left->right;
    TreeNode *v = tree->main_node->left->right;
    TreeNode *derivative_u = differentiate_branch(source.main_node->left->left->right, variable);
    TreeNode *derivative_v = differentiate_branch(source.main_node->left->right, variable);
    free_tree(&source);
    if (derivative_u == NULL) return false;
    if (derivative_v == NULL) {
        free_branch(derivative_u);
        return false;
    }
    TreeNode *u_copy = branch_copy(u);
    TreeNode *m = create_node(BINARY_FUNC_NODE, 2, tree->main_node->left);
    m->func = SUB;
    TreeNode *m1 = create_node(BINARY_FUNC_NODE, 2, m);
    m1->func = MULT; m1->right = derivative_v; m1->left = u_copy;
    derivative_v->parent = m1; u_copy->parent = m1;
    TreeNode *m2 = create_node(BINARY_FUNC_NODE, 1, m);
    m2->func = MULT; m2->right = derivative_u; derivative_u->parent = m2;
    TreeNode *m3 = create_node(BINARY_FUNC_NODE, 1, m2);
    m3->func = MULT; m3->right = v; v->parent = m3;
    TreeNode *t_node = create_node(NUM_NODE, 1, m3);
    t_node->value = t;
    tree->main_node->left->left->left->value += 1.0;
    reduce_tree(tree);
    return true;
}

bool differentiate_tree(Tree *tree, const char *variable) {
    if (tree->main_node == NULL || tree->main_node->left == NULL || !is_variable_name(variable))
        return false;

    if (tree->main_node->left->type == BINARY_FUNC_NODE && tree->main_node->left->func &&
        tree->main_node->left->left->type == BINARY_FUNC_NODE && tree->main_node->left->left->func == POW &&
        tree->main_node->left->left->left->type == NUM_NODE) {
        if (simple_dif(tree, variable)) return true;
        return false;
    }

    Tree source = {branch_copy(tree->main_node)};
    if (source.main_node == NULL) return false;
    reduce_tree(&source);
    TreeNode *derivative = differentiate_branch(source.main_node->left, variable);
    free_tree(&source);
    if (derivative == NULL) return false;

    replace_branch(&tree->main_node->left, derivative);
    reduce_tree(tree);
    return true;
}
