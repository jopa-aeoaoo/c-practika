#include <stdio.h>

int main() {
    float x,y;
    float rsmall = 0.5;
    float rbig = 1;
    float dist;
    printf("Введите x и y: ");
    if (scanf("%f %f", &x, &y) != 2)
        return 1;
    dist = x*x+y*y;
    if (x >= 0 && y >= 0 &&
        dist >= rsmall * rsmall && dist <= rbig * rbig) {
	printf("YES\n");
   } else {
	printf("NO\n");
   }
return 0;
}
