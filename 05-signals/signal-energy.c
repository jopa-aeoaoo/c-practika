#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#define N 10
int main(void)
{
    srand((unsigned)time(NULL));
    double re[N], im[N], energy = 0;
    int imax = 0;
    for (int k = 0; k < N; k++) {
        re[k] = (rand() % 256) * 256 + rand() % 256 - 32768;
        im[k] = (rand() % 256) * 256 + rand() % 256 - 32768;
        energy += re[k] * re[k] + im[k] * im[k];
        if (re[k] > re[imax]) imax = k;
    }
    printf("Отсчёты сигнала:\n");
    for (int k = 0; k < N; k++)
        printf("s[%d] = %.1f + j*(%.1f)\n", k, re[k], im[k]);
    printf("\nЭнергия сигнала E = %.1f\n", energy);
    printf("Максимум реальной части: re[%d] = %.1f\n", imax, re[imax]);
    return 0;
}
