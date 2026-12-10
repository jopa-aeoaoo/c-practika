 #include <stdio.h>
#define SIZE      24
#define THRESHOLD 200
#define MIN_PAUSE 3
#define STEP_SEC  0.1

int main(void)
{
    int amp[SIZE] = {8, 12, 90, 40, 3000, 1500, 1400, 60, 50, 45, 900,
                     1300, 1100, 70, 1500, 1600, 55, 40, 1400, 1200, 80,
                     700, 1100, 1300};
    int start[SIZE], len[SIZE], count = 0, silence = 0;
    int i = 0, best = 0;
    while (i < SIZE) {
        if (amp[i] < THRESHOLD) {
            int begin = i;
            while (i < SIZE && amp[i] < THRESHOLD) i++;
            if (i - begin >= MIN_PAUSE) {
                start[count] = begin;
                len[count] = i - begin;
                silence += len[count];
                if (len[count] > len[best]) best = count;
                count++;
            }
        } else {
            i++;
        }
    }
    printf("Список пауз:\n");
    for (int k = 0; k < count; k++)
        printf("  пауза %d: начало %.1f с, длительность %.1f с\n", k + 1, start[k] * STEP_SEC, len[k] * STEP_SEC);
    printf("\nКоличество пауз: %d\n", count);
    if (count)
        printf("Самая длинная: пауза %d, начало %.1f с, длительность %.1f с\n", best + 1, start[best] * STEP_SEC, len[best] * STEP_SEC);
    else
        printf("Пауз не найдено\n");
    printf("\nОбщее время тишины: %.1f с из %.1f с\n", silence * STEP_SEC, SIZE * STEP_SEC);
    printf("Доля тишины: %.1f%%\n", 100.0 * silence / SIZE);
    return 0;
}
