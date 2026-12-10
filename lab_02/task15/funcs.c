#include "common.h"

bool primal(int a) {
    if (a == 1) return false;
    for (int i = 2; i <= a/i; i++) {
        if (a%i == 0)
            return false;
    }
    return true;
}

int Euclid_alg(int r0, int r1) {
    if (r0 < r1) {
        int t = r0;
        r0 = r1;
        r1 = t;
    }

    int r2 = r0 % r1;
    if (r2 == 0)
        return r1;
    Euclid_alg(r1, r2);
}

int lcm(int a, int b) {
    return a*b / Euclid_alg(a, b);
}