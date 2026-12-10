#include "common.h"

double zeta_func_natural(double s, double eps) {
    if (s <= 1 || eps <= 0) {
        printf("Некорректные параметры\n");
        return 0;
    }

    double cur_sum = 0;
    int n = 1;

    do {
        cur_sum += 1.0 / pow(n, s);
        n++;
    } while (1.0 / ((s-1) * pow(n, s-1)) > eps);

    return cur_sum;
}

double zeta_func_Euler(double s, double eps) {
    if (s <= 1 || eps <= 0) {
        printf("Некорректные параметры\n");
        return 0;
    }

    unsigned char *primal = bool_sieve(COUNT_PRIMAL, 1);
    if (primal == NULL) {
        printf("Ошибка выделения памяти\n");
        return 0;
    }

    double cur_mult = 1.0 / (1 - pow(2, -s));
    for (int p = 3; p < COUNT_PRIMAL; p += 2) {
        if (get_index(primal, p))
            cur_mult *= 1.0 / (1 - pow(p, -s));

        if (1.0 / ((s-1) * pow(p, s-1)) <= eps)
            break;
    }
    free(primal);
    return cur_mult;
}