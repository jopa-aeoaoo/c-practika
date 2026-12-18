#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "fileio.h"

int read_numbers(const char *path, BigNum *nums, int max) {
    FILE *f = fopen(path, "r");
    if (f == NULL) {
        printf("Не могу открыть файл %s\n", path);
        return -1;
    }

    char line[MAX_DIGITS + 10];
    int count = 0;
    int line_no = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line_no++;

        /* если в строке нет \n и файл не закончился - строка не влезла */
        if (strchr(line, '\n') == NULL && !feof(f)) {
            printf("Строка %d слишком длинная\n", line_no);
            fclose(f);
            return -1;
        }

        /* убираем пробелы и перевод строки в конце */
        int len = (int)strlen(line);
        while (len > 0 && isspace((unsigned char)line[len - 1])) {
            line[--len] = '\0';
        }

        /* пробелы в начале пропускаем, пустые строки тоже */
        char *s = line;
        while (isspace((unsigned char)*s)) {
            s++;
        }
        if (*s == '\0') {
            continue;
        }

        if (count == max) {
            printf("В файле слишком много чисел (максимум %d)\n", max);
            fclose(f);
            return -1;
        }
        if (!bn_from_string(s, &nums[count])) {
            printf("Строка %d: \"%s\" - это не целое число\n", line_no, s);
            fclose(f);
            return -1;
        }
        count++;
    }
    fclose(f);

    if (count == 0) {
        printf("Файл %s пустой\n", path);
        return -1;
    }
    return count;
}
