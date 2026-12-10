#include <stdio.h>
int replacebit(int x,int y,int i, int j){
	int bit = (x >> i)&1;
	y = y & ~(1<<j);
	return y | (bit << j);
}
int main() {
	int x = 13, y = 20, i = 2, j = 0;
	printf("Было y: %d\n", y);
	printf("Стало y: %d\n", replacebit(x, y, i, j));

   	return 0;
}
