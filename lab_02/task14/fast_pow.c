#include "common.h"

float float_fast_pow(float a, int n) {
    float res = 1.0;
    float cur = a;

    for (int i = 0; 1 << i <= n; i++) {
        if ((n >> i) & 1)
            res *= cur;
        cur *= cur;
    }

    return res;
}

int mult_find_fast_pow(int a, int n) {
    int res = 1;
    int cur = a;
    int pow = n - 2;

    for (int i = 0; 1 << i <= pow; i++) {
        if ((pow >> i) & 1)
            res = (res * cur) % n;
        cur = (cur * cur) % n;
    }

    return res;
}