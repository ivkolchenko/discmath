#include "common.h"

int Moebius_func(int a) {
    if (a == 1) return 0;

    int count_primal = 0;
    for (int i = 1; i <= a/i; i++) {
        if (a % i == 0) {
            int d1 = i, d2 = a/i;
            if (primal(d1)) {
                if (a % (d1*d1) == 0) return 0;
                else count_primal++;
            }
            if (primal(d2)) {
                if (a % (d2*d2) == 0) return 0;
                else count_primal++;
            }
        }
    }
    return (count_primal%2 == 0 ? 1 : -1);
}

int Tau(int a) {
    int count_divs = 0;
    for (int i = 1; i <= a/i; i++) {
        if (a%i == 0) {
            count_divs++;
            if (i != a/i) count_divs++;
        }
    }
    return count_divs;
}

int Euler_func(int a) {
    int res = 0;
    for (int i = 1; i < a; i++)
        if (Euclid_alg(a, i) == 1) res++;
    return res;
}

int Sigma1(int a) {
    int sum_divs = 0;
    for (int i = 1; i <= a/i; i++) {
        if (a%i == 0) {
            sum_divs += i;
            if (i != a/i) sum_divs += a/i;
        }
    }
    return sum_divs;
}

int Nju(int a) {
    if (primal(a)) return 1;

    int primal_divs = 0;
    for (int i = 2; i <= a/i; i++) {
        if (a%i == 0) {
            if (primal(i)) primal_divs++;
            if (i != a/i && primal(a/i)) primal_divs++;
        }
    }
    return primal_divs;
}

int Carmichael_func(int a) {
    int res = 1;

    while (a > 1) {
        int x = 1;
        for (int i = 2; i <= a/i; i++) {
            if (a%i == 0) {
                while (a % i == 0) {
                    x *= i;
                    a /= i;
                }
                break;
            }
        }
        if (x == 1) {
            x = a;
            a = 1;
        }
        if (x % 2 == 1 || x < 8) x = Euler_func(x);
        else x = Euler_func(x)/2;

        res = lcm(x, res);
    }

    return res;
}

double Mangoldt_func(int a) {
    if (Nju(a) == 1) {
        int prime = 0;
        for (int i = 2; i <= a/i; i++)
            if (a%i == 0) {
                prime = i;
                break;
            }
        if (prime == 0) prime = a;
        return log(prime);
    }
    else return 0;
}

int main() {

    int a;
    scanf("%d", &a);
    printf("µ(%d) = %d\n", a, Moebius_func(a));
    printf("τ(%d) = %d\n", a, Tau(a));
    printf("φ(%d) = %d\n", a, Euler_func(a));
    printf("σ1(%d) = %d\n", a, Sigma1(a));
    printf("ν(%d) = %d\n", a, Nju(a));
    printf("λ(%d) = %d\n", a, Carmichael_func(a));
    printf("Λ(%d) = %lf\n", a, Mangoldt_func(a));

    return 0;
}
