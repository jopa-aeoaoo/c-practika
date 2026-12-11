#include <stdio.h>

int main(void)
{
    char ch = 63;              /* 63 — код символа '?' */
    unsigned char uch = 'r';   /* 'r' — это число 114 */
    short j = 'b', k = 98;     /* 'b' и 98 — одно и то же число */

    printf("%c == %d\n", ch, ch);
    printf("%c == %d\n", uch, uch);
    printf("%c == %c\n", j, k);

    return 0;
}
