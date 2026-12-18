#include "common.h"

typedef struct {
    TreeNode *node;
    TreeNode *basis;
    double signed_weight;
    int sign;
    size_t group;
} ChainTerm;

static const double max_exact_exponent = 0x1p53;

static TreeNode *get_variable_power(TreeNode *node, double *exponent) {
    if (node->type == VAR_NODE) {
        *exponent = 1.0;
        return node;
    }
    if (node->type == BINARY_FUNC_NODE && node->func == POW &&
        node->right->type == VAR_NODE && node->left->type == NUM_NODE) {
        double value = node->left->value;
        if (value >= 1.0 && value <= max_exact_exponent && floor(value) == value) {
            *exponent = value;
            return node->right;
        }
    }
    return NULL;
}

static bool is_monomial(TreeNode *node) {
    if (is_product(node))
        return is_monomial(node->right) && is_monomial(node->left);
    double exponent;
    return get_variable_power(node, &exponent) != NULL;
}

static TreeNode *get_monomial(TreeNode *node, double *coefficient) {
    *coefficient = 1.0;
    if (is_product(node)) {
        if (node->left->type == NUM_NODE) {
            *coefficient = node->left->value;
            node = node->right;
        }
        else if (node->right->type == NUM_NODE) {
            *coefficient = node->right->value;
            node = node->left;
        }
    }
    return is_monomial(node) ? node : NULL;
}

static size_t read_chain_terms(PointerQueue *queue, ChainTerm *terms, int sign, bool product) {
    size_t count = 0;
    while (!pqueue_empty(queue)) {
        TreeNode *node = pqueue_pop(queue);
        double weight;
        TreeNode *basis = product ? get_variable_power(node, &weight) : get_monomial(node, &weight);
        if (basis != NULL)
            terms[count++] = (ChainTerm){node, basis, sign * weight, sign, 0};
    }
    return count;
}

static bool set_chain_weight(const ChainTerm *term, double value, bool product) {
    TreeNode *node = term->node;
    if (!product && value == 0.0) {
        set_node_number(node, 0.0);
        return true;
    }
    if (!product && value == 1.0) {
        if (node != term->basis)
            up_node(node, term->basis);
        return true;
    }
    if (node != term->basis) {
        TreeNode *number = node->left == term->basis ? node->right : node->left;
        number->value = value;
        return true;
    }
    TreeNode *operation = create_number_operation(product ? POW : MULT, value);
    if (operation == NULL) return false;
    attach_number_operation(parent_link(node), operation);
    return true;
}

static bool same_chain_basis(const ChainTerm *first, const ChainTerm *second, bool product) {
    if (product)
        return strcmp(first->basis->var, second->basis->var) == 0;
    return branch_compare(first->basis, second->basis);
}

static bool merge_chain_terms(ChainTerm *terms, size_t count, bool product) {
    bool changed = false;
    for (size_t i = 0; i < count; i++) {
        ChainTerm *term = &terms[i];
        if (term->group != 0) continue;

        double combined = term->signed_weight;
        bool has_match = false;
        bool exact_exponent = true;
        for (size_t j = i + 1; j < count; j++) {
            ChainTerm *candidate = &terms[j];
            if (candidate->group != 0 || !same_chain_basis(term, candidate, product))
                continue;
            candidate->group = i + 1;
            has_match = true;
            if (product && candidate->signed_weight > max_exact_exponent - combined)
                exact_exponent = false;
            combined += candidate->signed_weight;
        }
        if (!has_match || !exact_exponent || !isfinite(combined) ||
            !set_chain_weight(term, term->sign * combined, product))
            continue;

        changed = true;
        for (size_t j = i + 1; j < count; j++) {
            if (terms[j].group == i + 1)
                set_node_number(terms[j].node, product ? 1.0 : 0.0);
        }
    }
    return changed;
}

bool merge_chain(TreeNode *node, bool product) {
    PointerQueue positive, negative;
    pqueue_init(&positive);
    pqueue_init(&negative);
    double constants = product ? 1.0 : 0.0;
    if (product)
        build_mult_queue(node, &constants, &positive);
    else
        build_addict_queue(node, &constants, &positive, &negative);

    size_t count = positive.len + negative.len;
    ChainTerm *terms = count > 1 ? calloc(count, sizeof(*terms)) : NULL;
    bool changed = false;
    if (terms != NULL) {
        size_t used = read_chain_terms(&positive, terms, 1, product);
        used += read_chain_terms(&negative, terms + used, -1, product);
        changed = merge_chain_terms(terms, used, product);
        free(terms);
    }
    pqueue_clear(&positive);
    pqueue_clear(&negative);
    return changed;
}
