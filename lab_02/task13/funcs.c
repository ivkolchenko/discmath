#include "common.h"

int to_polynome(char *s) {
    int res = 0;
    for (int i = 0; s[i] != 0; i++) {
        if (s[i] == 'x') {
            if (isdigit(s[i + 1])) {
                int index = s[i + 1] - '0';
                res |= 1 << index;
            }
            else
                res |= 2;
        }
        else if (s[i] == '1' && (i == 0 || s[i - 1] != 'x'))
            res |= 1;
    }

    return res;
}

void print_polynome(int polynome) {
    bool started = false;
    for (int i = 8; i >= 0; i--) {
        if ((polynome >> i) & 1) {
            if (started)
                printf("+");
            started = true;
            if (i > 0)
                printf("x");
            else
                printf("1");
            if (i > 1)
                printf("%d", i);
        }
    }
    if (!started)
        printf("0");
    printf("\n");
}

int Euclid_alg(int r0, int r1, int t0, int t1) {
    // r0 = q*r1 + r2 x2+1
    int r2 = mod_polynome(r0, r1);
    int q = del_polynome(r0, r1);
    int t2 = t0 ^ mult_polynome(q, t1);
    if (r2 == 0 && r1 != 1) {
        printf("Обратного элемента нет!\n");
        return 0;
    }
    else if (r2 == 0) return t1;


    return Euclid_alg(r1, r2, t1, t2);
}

void find_primal_polys(bool polys[256]) {
    for (int i = 1; i < 256; i += 2) {
        bool primal = true;

        for (int j = 2; j < 256; j++) {
            if (mod_polynome((1 << 8) + i, j) == 0) {
                primal = false;
                break;
            }
        }
        if (primal) polys[i] = true;
    }
}