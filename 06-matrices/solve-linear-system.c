#include <stdio.h>
#include <math.h>

int n;
double A[10][10], B[10];
double det(int size, double m[10][10]) {
    if (size == 1) return m[0][0];
    double d = 0;
    for (int c = 0; c < size; c++) {
        double sub[10][10];
        for (int i = 1; i < size; i++)
            for (int j = 0, k = 0; j < size; j++)
                if (j != c) sub[i-1][k++] = m[i][j];
        d += m[0][c] * pow(-1, c) * det(size - 1, sub);
    }
    return d;
}
int main() {
    if (scanf("%d", &n) != 1)
        return 1;
    if (n < 1 || n > 10) {
        printf("Размер матрицы должен быть от 1 до 10.\n");
        return 1;
    }
    printf("Матрица A:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%lf", &A[i][j]) != 1)
                return 1;
        }
    }
    printf("Вектор B:\n");
    for (int i = 0; i < n; i++) {
        if (scanf("%lf", &B[i]) != 1)
            return 1;
    }
    double dA = det(n, A);
    if (fabs(dA) < 1e-9) {
        printf("No solution\n");
        return 0;
    }

    for (int k = 0; k < n; k++) {
        double T[10][10];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                T[i][j] = (j == k) ? B[i] : A[i][j];
        printf("x%d = %.2f\n", k + 1, det(n, T) / dA);
    }

    return 0;
}
