#include <stdio.h>
int main(){
	int a,n,s,k;
	printf("Введите целое число: ");
	if (scanf("%d", &a) != 1)
		return 1;
	for(n = a, s = 0; n!=0;n = n/10){
		k = n%10;
		s = s+k;
	}
	printf("Сумма чисел равна: %d\n ",s);
	return 0;
}
