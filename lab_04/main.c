#include <stdio.h>
#include "common.h"

int main() {
    Tree test;
    create_tree(&test, "(15*x+1)/(1+x*16)");
    print_tree(&test);
    reduce_tree(&test);
    print_tree(&test);
    printf("%d", branch_compare(test.main_node->left->left,
        test.main_node->left->right));
}
