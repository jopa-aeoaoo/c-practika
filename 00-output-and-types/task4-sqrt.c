#include <stdio.h>
#include <math.h>

int main(void)
{
    double x = 0.5;
    double result = sqrt(x);

    /* %g печатает 0.5 без лишних нулей, %.6f — ровно 6 знаков после точки. */
    printf("The square root of %g is %.6f\n", x, result);

    return 0;
}
