#include <stdio.h>

int main(void)
{
    int year;

    printf("Enter year: ");
    if (scanf("%d", &year) != 1)
        return 1;

    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        printf("YES\n");
    else
        printf("NO\n");

    return 0;
}
