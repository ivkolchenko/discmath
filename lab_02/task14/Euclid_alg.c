#include "common.h"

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

int *extended_Euclid_alg(int r0, int r1, int t0, int t1) {
    if (r0 < r1) {
        int t = r0;
        r0 = r1;
        r1 = t;
    }

    int q = r0 / r1;
    int r2 = r0 % r1;
    int t2 = t0 - t1*q;

    if (r2 == 0) {
        int *res = (int*)malloc(3 * sizeof(int));
        res[0] = r1; res[1] = t0; res[2] = t1;
        return res;
    }
    return extended_Euclid_alg(r1, r2, t1, t2);
}