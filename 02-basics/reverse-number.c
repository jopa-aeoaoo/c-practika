#include <stdio.h>
#include <math.h>
	int main(){
	int a, n,s,k;
	printf("Введите a: ");
	if (scanf("%d", &a)!=1){
		return 1;
	}
	for (n=a, s=0;n!=0; n=n/10){
		 k = n%10;
		 s = s*10+k;
	}
	printf("Перевернутое a:%d\n", s);
	return 0;
}
