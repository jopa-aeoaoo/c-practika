#include <stdio.h>

int main(void)
{
    const int value = 555;
    const int words = 59;
    const int letters = 1004;
    const int digits = 8;
    const double a = 0.1;
    const double b = 0.2;

    printf("|%d|\n", value);
    printf("|%11d|\n", value);
    printf("|%-11d|\n", value);

    printf("\n");
    printf("%-11s%6d\n", "Words:", words);
    printf("%-11s%6d\n", "Letters:", letters);
    printf("%-11s%6d\n", "Digits:", digits);

    printf("\n");
    printf("a = %f; b = %f\n", a, b);
    printf("a + b = %.17g\n", a + b);

    return 0;
}
