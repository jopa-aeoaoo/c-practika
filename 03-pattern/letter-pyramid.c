#include <stdio.h>
int main(){
	int a = 6;
	for (int i = 0;i<a;i++){
		for (int j = 0;j<(a - 1 - i)*2;j++){
			printf(" ");
		}
		for (int j=i;j>=0;j=j-1){
			printf("%c", 'A' +j);
			if (j>0||i>0){
				printf(" ");
			}
		}
		for (int j = 1;j<=i;j++){
			printf("%c", 'A' +j);
			if (j<i){
				printf(" ");
			}
		}
		printf("\n");
	}
	return 0;
}


