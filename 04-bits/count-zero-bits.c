#include <stdio.h>
int main(){
	int a;
	int zc = 0; 
	printf("Введите число: ");
	if (scanf("%d", &a) != 1)
		return 1;
	for (int i = 3; i <=13;i++){
		if (((a >> i)&1)==0){
			zc = zc + 1;
		}
	}
	printf("%d\n",zc);
	return 0;
}



