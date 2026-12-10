#include <stdio.h>
#define N 3

double A[N][N] = {
    {2.0, 3.0, -1.0},
    {4.0, 1.0, 2.0},
    {1.0, -2.0, 3.0}
};

int main() {
    printf("%6.2f %6.2f %6.2f\n", A[0][0], A[0][1], A[0][2]);
    printf("%6.2f %6.2f %6.2f\n", A[1][0], A[1][1], A[1][2]);
    printf("%6.2f %6.2f %6.2f\n", A[2][0], A[2][1], A[2][2]);
    return 0;
}
