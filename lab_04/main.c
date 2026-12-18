#include "common.h"

bool check_task_exp(char *expression, double answers[]) {
    Tree tree;
    create_tree(&tree, expression);

    VariableTrie vars = {0};
    variable_trie_set(&vars, "x", 0.0);

    for (int i = 0; i < 6; i++) {
        differentiate_tree(&tree, "x");
        CalcResult result = calculate_tree(&tree, &vars);
        if (result.status != CALC_OK || fabs(result.value - answers[i]) > EPS) {
            free_tree(&tree);
            variable_trie_clear(&vars);
            return 0;
        }
    }
    free_tree(&tree);
    variable_trie_clear(&vars);
    return 1;
}

bool check_task_common(char *expression, double answers[]) {
    Tree tree;
    create_tree(&tree, expression);

    VariableTrie vars = {0};
    variable_trie_set(&vars, "x", 0.0);

    double fact = 1.0;

    for (int i = 0; i < 6; i++) {
        fact *= i + 1;
        differentiate_tree(&tree, "x");
        CalcResult result = calculate_tree(&tree, &vars);
        if (result.status != CALC_OK ||
            fabs(result.value/fact - answers[i]) > EPS) {
            free_tree(&tree);
            variable_trie_clear(&vars);
            return 0;
        }
    }
    free_tree(&tree);
    variable_trie_clear(&vars);
    return 1;
}

void task31() {
    double task21_answers[] = {1.0, 1.0, 2.0, 3.0, 5.0, 8.0};
    if (check_task_common("x/(1-x-x^2)", task21_answers))
        printf("Задание 21 успешно валидировано!\n");
    double task22_answers[] = {1.0, 2.0, 5.0, 14.0, 42.0, 132.0};
    if (check_task_common("2/(1+(1-4*x)^(1/2))", task22_answers))
        printf("Задание 22 успешно валидировано!\n");
    ///
    double task24_answers[] = {1.0, 3.0/2.0, 11.0/6.0, 25.0/12.0, 137.0/60.0, 147.0/60.0};
    if (check_task_common("~ln(1-x)/(1-x)", task24_answers))
        printf("Задание 24 успешно валидировано!\n");
    double task25_answers[] = {1.0, 2.0, 5.0, 15.0, 52.0, 203.0};
    if (check_task_exp("c_e^(c_e^x-1)", task25_answers))
        printf("Задание 25 успешно валидировано!\n");
    double task26_answers[] = {1.0, 1.0, 2.0, 5.0, 16.0, 61.0};
    if (check_task_exp("(1+sin(x))/cos(x)", task26_answers))
        printf("Задание 26 успешно валидировано!\n");
    ///
    double task28_answers[] = {2.0, 6.0, 20.0, 70.0, 252.0, 924.0};
    if (check_task_common("1/(1-4*x)^(1/2)", task28_answers))
        printf("Задание 28 успешно валидировано!\n");
    double task29_answers[] = {0.0, -1.0, 0.0, 8.0, 0.0, -127.0};
    if (check_task_exp("c_e^(cos(sin(x))-1)", task29_answers))
        printf("Задание 29 успешно валидировано!\n");
    double task30_answers[] = {0.0, 1.0, 2.0, 9.0, 44.0, 265.0};
    if (check_task_exp("c_e^(~x)/(1-x)", task30_answers))
        printf("Задание 30 успешно валидировано!\n");
}

double task34(unsigned int k) {
    if (k < 1 || k > 2) return 0.0;
    Tree tree_bernulli;

    create_tree(&tree_bernulli, "z/(c_e^z-1)");
    double fact = 1.0;
    for (int i = 1; i <= k*2; i++) {
        differentiate_tree(&tree_bernulli, "z");
        fact *= i;
    }

    double bernulli = Lopital_zero(&tree_bernulli, "z");
    double result = bernulli * pow(2 * M_PI, 2 * k) / 2.0 / fact;
    double mn = k % 2 == 1 ? 1.0 : -1.0;
    free_tree(&tree_bernulli);
    printf("pi^%d / %lf\n", 2*k, 2.0 * fact / pow(2.0, 2*k) / bernulli * mn);

    return result * mn;
}

double task35(double eps) {
    double sum = 0;
    Tree H_tree;
    create_tree(&H_tree, "~ln(1-x)/(1-x)");
    VariableTrie vars = {0};
    variable_trie_set(&vars, "x", 0.0);
    double fact = 1.0;
    double n = 0.0;
    while (fabs(1.2020569 - sum / 2) > eps) {
        n += 1.0;
        fact *= n;
        differentiate_tree(&H_tree, "x");
        sum += calculate_tree(&H_tree, &vars).value/fact / n / n;
    }
    variable_trie_clear(&vars);
    free_tree(&H_tree);
    return sum / 2.0;
}


int main() {
    task31();
    printf("%lf\n%lf", task34(2), task35(0.3));
}
