#include "common.h"

void edit_index(unsigned char *mas, int index, bool to) {
    if (to)
        mas[index/8] |= 1 << (index % 8);
    else
        mas[index/8] &= (1 << (index % 8)) ^ 255;
}

void xor_index(unsigned char *mas, int index) {
    mas[index/8] ^= 1 << (index % 8);
}

bool get_index(unsigned char *mas, int index) {
    return mas[index/8] & (1 << (index % 8));
}

unsigned char *bool_sieve(unsigned int N, int mode) {
    unsigned char *res = (void*)malloc((N+1)/8 + ((N+1)%8 != 0));
    if (res == NULL) {
        return nullptr;
    }
    memset(res, (mode > 0 ? 255 : 0), N/8 + (N%8 != 0));
    edit_index(res, 0, 0);

    //Нахождение простых чисел
    if (mode == 1) {
        edit_index(res, 1, 0);

        for (int i = 2; i <= N; i++) {
            if (get_index(res, i)) {
                for (int j = 2*i; j <= N; j += i)
                    edit_index(res, j, 0);
            }
        }
    }
    //Нахождение функции Мебиуса - вычеркивание квадратов
    else if (mode == 2) {
        for (int i = 2; i <= N; i++) {
            if (get_index(res, i) && N/i >= i) {
                for (int j = i*i; j <= N; j += i*i)
                    edit_index(res, j, 0);
            }
        }
    }
    //Нахождение функции Мебиуса - четность
    else if (mode == -1) {
        unsigned char *primal = bool_sieve(N, 1);

        for (int i = 2; i <= N; i++) {
            if (get_index(primal, i)) {
                for (int j = i; j <= N; j += i)
                    xor_index(res, j);
            }
        }
        free(primal);
    }
    else {
        free(res);
        return nullptr;
    }
    return res;
}

int *int_sieve(unsigned int N, int mode) {
    int *res = (void*)malloc((N+1) * sizeof(int));
    if (res == NULL) {
        return nullptr;
    }
    memset(res, 0, (N+1) * sizeof(int));

    //Количество делителей
    if (mode == 1) {
        for (int i = 1; i <= N; i++) {
            for (int j = i; j <= N; j += i)
                res[j] += 1;
        }
    }
    //Функция Эйлера
    else if (mode == 2) {
        unsigned char *primal = bool_sieve(N, 1);

        res[1] = 1;
        for (int i = 2; i <= N; i++) {
            if (get_index(primal, i)) {
                for (int j = i; j <= N; j += i) {
                    if (res[j] == 0) res[j] = j;
                    res[j] -= res[j]/i;
                }
            }
        }
        free(primal);
    }
    else {
        free(res);
        return nullptr;
    }
    return res;
}