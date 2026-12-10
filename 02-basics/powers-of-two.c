#include <stdio.h>

int main() {
	int m = 1;
	int k = 0;
	int n;
	printf("Введите степень 2: ");
	if (scanf("%d", &n) != 1)
		return 1;
	for (k = 0,m =1;m<=n;k++, m = m*2){
		printf("%d\n", k-1);
	}
	return 0;
}
