//
// Created by happy on 16.10.2026.
//

#ifndef TASK13_COMMON_H
#define TASK13_COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int to_polynome(char *s);
void print_polynome(int polynome);
int mult_polynome(int polynome1, int polynome2);
int mod_polynome(int polynome, int mod);
int del_polynome(int polynome, int del);
int Euclid_alg(int r0, int r1, int t0, int t1);
void find_primal_polys(bool polys[256]);

#endif //TASK13_COMMON_H
