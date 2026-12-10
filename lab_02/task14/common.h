#ifndef TASK14_COMMON_H
#define TASK14_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

int Euclid_alg(int r0, int r1);
int *extended_Euclid_alg(int r0, int r1, int t0, int t1);
float float_fast_pow(float a, int n);
int mult_find_fast_pow(int a, int n);

#endif //TASK14_COMMON_H
