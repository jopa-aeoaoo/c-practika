#include <stdio.h>

/*
 * Вариант 10: закрашена область под параболой y = 1 - x^2
 * между x = -1 и x = 1 (включая границы).
 */
int main(void)
{
    double x, y;

    printf("Enter x and y: ");
    if (scanf("%lf %lf", &x, &y) != 2)
        return 1;

    if (x >= -1.0 && x <= 1.0 && y >= 0.0 && y <= 1.0 - x * x)
        printf("YES\n");
    else
        printf("NO\n");

    return 0;
}
