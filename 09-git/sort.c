/*
 * sort.c — сортировка пузырьком и демонстрация работы.
 * Практическое задание 9, оценка 4.
 */

#include <stdio.h>

void bubble_sort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }
}

int main(void)
{
    int a[] = {4, 2, 0, 7};
    int n = (int)(sizeof(a) / sizeof(a[0]));

    bubble_sort(a, n);

    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    return 0;
}
