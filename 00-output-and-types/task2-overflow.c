#include <stdio.h>
#include <limits.h>

int main(void)
{
    int max = INT_MAX;
    unsigned int zero = 0;
    signed char min = SCHAR_MIN;

    printf("max int: %d\n", max);
    /* Прибавляем единицу через unsigned, чтобы переполнение было определено. */
    printf("max + 1: %d\n", (int)((unsigned int)max + 1u));
    printf("unsigned 0 - 1: %u\n", zero - 1);
    printf("min char: %hhd\n", min);
    printf("min - 1: %hhd\n", (signed char)(min - 1));

    return 0;
}
