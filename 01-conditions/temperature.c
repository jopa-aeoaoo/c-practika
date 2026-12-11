#include <stdio.h>

int main(void)
{
    double temperature;
    char unit;

    printf("Input temperature: ");
    if (scanf("%lf %c", &temperature, &unit) != 2)
        return 1;

    if (unit == 'c' || unit == 'C') {
        double fahrenheit = temperature * 9.0 / 5.0 + 32.0;
        printf("Output temperature: %.1ff\n", fahrenheit);
    } else if (unit == 'f' || unit == 'F') {
        double celsius = (temperature - 32.0) * 5.0 / 9.0;
        printf("Output temperature: %.1fc\n", celsius);
    } else {
        printf("Output error\n");
    }

    return 0;
}
