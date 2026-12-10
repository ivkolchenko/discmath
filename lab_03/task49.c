#include "common.h"

int Moebius_func(unsigned int n) {
    if (n < 1 || n > 1e7) {
        printf("Превышено допустимое значение n\n");
    }

    unsigned char *squares_check = bool_sieve(n, 2);
    unsigned char *count_mod2 = bool_sieve(n, -1);

    bool sq_check = get_index(squares_check, n);
    free(squares_check);
    bool cnt_m2 = get_index(count_mod2, n);
    free(count_mod2);

    return sq_check * (cnt_m2 ? -1 : 1);
}

int Euler_func(unsigned int n) {
    if (n < 1 || n > 1e7) {
        printf("Превышено допустимое значение n\n");
    }

    int *sieve = int_sieve(n, 2);
    int res = sieve[n];
    free(sieve);
    return res;
}

int tau_func(unsigned int n) {
    if (n < 1 || n > 1e7) {
        printf("Превышено допустимое значение n\n");
    }

    int *sieve = int_sieve(n, 1);
    int res = sieve[n];
    free(sieve);
    return res;
}