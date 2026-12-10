#include "common.h"

int mult_polynome(int polynome1, int polynome2) {
    int res = 0;
    for (int i = 0; i < 17; i++) {
        if ((polynome1 >> i) & 1) {
            res ^= polynome2 << i;
        }
    }
    return res;
}

int mod_polynome(int polynome, int mod) {
    int higher_pow = 0;
    for (int i = 8; i >= 0; i--) {
        if ((mod >> i) & 1) {
            higher_pow = i;
            break;
        }
    }

    while (polynome >> higher_pow) {
        int poly_higher_pow = 0;
        for (int i = 16; i >= 0; i--) {
            if ((polynome >> i) & 1) {
                poly_higher_pow = i;
                break;
            }
        }

        int tmp_mod = mod << (poly_higher_pow - higher_pow);
        polynome ^= tmp_mod;
    }

    return polynome;
}

int del_polynome(int polynome, int del) {
    int res = 0;
    int higher_pow = 0;
    for (int i = 8; i >= 0; i--) {
        if ((del >> i) & 1) {
            higher_pow = i;
            break;
        }
    }

    while (polynome >> higher_pow) {
        int poly_higher_pow = 0;
        for (int i = 16; i >= 0; i--) {
            if ((polynome >> i) & 1) {
                poly_higher_pow = i;
                break;
            }
        }

        int tmp_del = del << (poly_higher_pow - higher_pow);
        polynome ^= tmp_del;
        res ^= 1 << (poly_higher_pow - higher_pow);
    }

    return res;
}