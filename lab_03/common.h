//
// Created by happy on 03.11.2026.
//

#ifndef LAB_03_COMMON_H
#define LAB_03_COMMON_H
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define COUNT_PRIMAL 10000000

unsigned char *bool_sieve(unsigned int N, int mode);
void edit_index(unsigned char *mas, int index, bool to);
bool get_index(unsigned char *mas, int index);
void xor_index(unsigned char *mas, int index);
int *int_sieve(unsigned int N, int mode);

double zeta_func_natural(double s, double eps);
double zeta_func_Euler(double s, double eps);

int Moebius_func(unsigned int n);
int Euler_func(unsigned int n);
int tau_func(unsigned int n);
#endif //LAB_03_COMMON_H
