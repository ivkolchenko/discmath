#include "common.h"

CalcResult calculate_node(TreeNode *node, const VariableTrie *variables) {
    CalcResult result = {CALC_OK};
    if (node->type == NUM_NODE) {
        result.value = node->value;
    }
    else if (node->type == VAR_NODE) {
        if (!variable_trie_get(variables, node->var, &result.value))
            result.status = CALC_MISSING_VARIABLE;
    }
    else if (node->type == MAIN_NODE)
        result = calculate_node(node->left, variables);
    else if (node->type == UNARY_FUNC_NODE) {
        CalcResult left_result = calculate_node(node->left, variables);
        if (left_result.status != CALC_OK) return left_result;

        if (node->func == SIN) result.value = sin(left_result.value);
        else if (node->func == COS) result.value = cos(left_result.value);
        else if (node->func == TG) result.value = tan(left_result.value);
        else if (node->func == CTG) result.value = 1 / tan(left_result.value);
        else if (node->func == LN) result.value = log(left_result.value);
        else if (node->func == ADD_INVERSE) result.value = -left_result.value;
        else if (node->func == MULT_INVERSE) result.value = 1 / left_result.value;
    }
    else if (node->type == BINARY_FUNC_NODE) {
        CalcResult left_result = calculate_node(node->left, variables);
        if (left_result.status != CALC_OK) return left_result;
        CalcResult right_result = calculate_node(node->right, variables);
        if (right_result.status != CALC_OK) return right_result;

        if (node->func == ADD)
            result.value = right_result.value + left_result.value;
        if (node->func == SUB)
            result.value = right_result.value - left_result.value;
        if (node->func == MULT)
            result.value = right_result.value * left_result.value;
        if (node->func == DIV) {
            if (fabs(left_result.value) < EPS) result.status = CALC_DIVISION_BY_ZERO;
            else result.value = right_result.value / left_result.value;
        }
        if (node->func == POW)
            result.value = pow(right_result.value, left_result.value);
        if (node->func == LOG)
            result.value = log(right_result.value) / log(left_result.value);
        if (node->func == DIF)
            result.status = CALC_DIF_ERROR;
    }
    return result;
}

bool node_calculate_reduce(TreeNode *node) {
    if (node->left == NULL || node->left->type != NUM_NODE)
        return false;

    CalcResult result;
    if (node->type == BINARY_FUNC_NODE) {
        if (node->right == NULL || node->right->type != NUM_NODE)
            return false;
    }
    result = calculate_node(node, NULL);
    if (result.status != CALC_OK)
        return false;

    set_node_number(node, result.value);
    return true;
}

CalcResult calculate_tree(const Tree *tree, const VariableTrie *variables) {
    return calculate_node(tree->main_node, variables);
}


double Lopital_zero(Tree *tree, char *var) {
    TreeNode* left_main = malloc(sizeof(TreeNode));
    TreeNode* right_main = malloc(sizeof(TreeNode));
    Tree left_tree = {left_main};
    Tree right_tree = {right_main};

    left_main->type = MAIN_NODE;
    right_main->type = MAIN_NODE;
    left_main->left = branch_copy(tree->main_node->left->left);
    right_main->left = branch_copy(tree->main_node->left->right);
    left_main->right = NULL;
    right_main->right = NULL;
    left_main->parent = NULL;
    right_main->parent = NULL;
    left_main->left->parent = left_main;
    right_main->left->parent = right_main;

    VariableTrie vars = {0};
    variable_trie_set(&vars, var, 0.0);

    while (fabs(calculate_tree(&left_tree, &vars).value) < EPS) {
        differentiate_tree(&left_tree, var);
        differentiate_tree(&right_tree, var);
    }
    double result =  calculate_tree(&right_tree, &vars).value / calculate_tree(&left_tree, &vars).value;
    free_tree(&left_tree);
    free_tree(&right_tree);
    return result;
}
