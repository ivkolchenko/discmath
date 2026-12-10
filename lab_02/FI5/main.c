#include <stdio.h>
#define task1

int main() {
    int n;
    scanf("%d", &n);

#ifdef task1
    int matrix[64];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &matrix[i * 8 + j]);
        }
    }

    for (int i = 0; i < 4; i++) {
        printf("%d ", matrix[(i*8) + (n - i - 1)]);
    }

    for (int i = 0; i < 3; i++) {
        printf("%d ", matrix[i + ((2 - i) * 8)]);
    }

    for (int i = 0; i < 2; i++) {
        printf("%d ", matrix[(1 - i) + (i*8)]);
    }

    for (int i = 0; i < 3; i++) {
        printf("%d ", matrix[(i + 1) + ((3 - i) * 8)]);
    }

    for (int i = 0; i < 2; i++) {
        printf("%d ", matrix[(3 - i) + ((2 + i)*8)]);
    }

    printf("%d ", matrix[0]);
    printf("%d ", matrix[(n-1)*8 + n - 1]);
#endif

#ifdef task2
    FILE *file = fopen("/mnt/c/Projects/DiscMath/lab_02/FI5/matrix.txt", "r");
    int matrix[64];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(file, "%d", &matrix[i * 8 + j]);
        }
    }

    int matrix_upper[64] = {};
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            matrix_upper[i*8 + j] = matrix[i*8 + j];
        }
    }

    int max_lower = -1e9;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i+1; j++) {
            max_lower = matrix[i*8 + j] > max_lower ? matrix[i*8 + j] : max_lower;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matrix_upper[i*8 + j] *= max_lower;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", matrix_upper[i*8 + j]);
        }
        printf("\n");
    }

    fclose(file);
#endif

}
