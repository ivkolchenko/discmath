#include "common.h"
#define TASK48

int main() {
#ifdef TASK48
    double s, eps;
    scanf("%lf%lf", &s, &eps);
    printf("%lf\n%lf", zeta_func_natural(s, eps), zeta_func_Euler(s, eps));
#endif
#ifdef TASK49
    int n;
    scanf("%d", &n);
    printf("µ(%d) = %d\n", n, Moebius_func(n));
    printf("φ(%d) = %d\n", n, Euler_func(n));
    printf("τ(%d) = %d\n", n, tau_func(n));
#endif
    return 0;
}
