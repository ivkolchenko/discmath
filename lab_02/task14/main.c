#include "common.h"

#define POINT4

int main() {

#ifdef POINT1
    int a1, b1;
    scanf("%d%d", &a1, &b1);

    printf("%d\n", Euclid_alg(a1, b1));
#endif
#ifdef POINT2
    int a2, b2;
    scanf("%d%d", &a2, &b2);

    int *res = extended_Euclid_alg(a2, b2, 0, 1);
    printf("НОД: %d\nСоотношение Безу: (%d*%d) + (%d*%d) = %d\n",
        res[0], res[1], MAX(a2, b2), res[2], MIN(a2, b2), res[0]);
    free(res);
#endif
#ifdef POINT3
    float a3;
    int n3;
    scanf("%f%d", &a3, &n3);

    printf("%f\n", float_fast_pow(a3, n3));
#endif
#ifdef POINT4
    int n4, x4;
    scanf("%d%d", &n4, &x4);

    int *res = extended_Euclid_alg(x4, n4, 0, 1);
    printf("%d\n", (res[2] % n4 + n4) % n4);
    free(res);
#endif
#ifdef POINT5
    int n5, x5;
    scanf("%d%d", &n5, &x5);

    mult_find_fast_pow(x5, n5);
    printf("%d\n", mult_find_fast_pow(x5, n5));
#endif
    return 0;
}
