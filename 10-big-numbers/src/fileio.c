#include "fileio.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void set_error(char *buffer, size_t size, const char *format, ...)
{
    if (!buffer || size == 0)
        return;

    va_list args;
    va_start(args, format);
    vsnprintf(buffer, size, format, args);
    va_end(args);
}

void numbers_init(NumberList *list)
{
    if (!list)
        return;
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void numbers_free(NumberList *list)
{
    if (!list)
        return;
    free(list->items);
    numbers_init(list);
}

int numbers_push(NumberList *list, const BigNum *value)
{
    if (!list || !value)
        return -1;

    if (list->count == list->capacity) {
        size_t next_capacity = list->capacity ? list->capacity * 2 : 8;
        BigNum *next_items = realloc(list->items,
                                     next_capacity * sizeof *next_items);
        if (!next_items)
            return -1;
        list->items = next_items;
        list->capacity = next_capacity;
    }

    list->items[list->count++] = *value;
    return 0;
}

int numbers_load(const char *path, NumberList *list,
                 char *error, size_t error_size)
{
    if (error && error_size)
        error[0] = '\0';
    if (!path || !list) {
        set_error(error, error_size, "не задан файл или список");
        return -1;
    }

    FILE *file = fopen(path, "r");
    if (!file) {
        set_error(error, error_size, "не удалось открыть файл \"%s\"", path);
        return -1;
    }

    NumberList loaded;
    numbers_init(&loaded);

    char line[BN_MAX_DIGITS + 64];
    unsigned long line_number = 0;

    while (fgets(line, sizeof line, file)) {
        line_number++;

        size_t length = strlen(line);
        if (length == sizeof line - 1 && line[length - 1] != '\n' && !feof(file)) {
            set_error(error, error_size,
                      "строка %lu слишком длинная (больше %d символов)",
                      line_number, BN_MAX_DIGITS);
            fclose(file);
            numbers_free(&loaded);
            return -1;
        }

        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r'))
            line[--length] = '\0';

        char *start = line;
        while (*start && isspace((unsigned char)*start))
            start++;

        char *end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1]))
            *--end = '\0';

        if (*start == '\0')
            continue;

        BigNum value;
        if (bn_from_string(start, &value) != 0) {
            set_error(error, error_size,
                      "строка %lu: \"%.60s%s\" — это не целое число",
                      line_number, start, strlen(start) > 60 ? "..." : "");
            fclose(file);
            numbers_free(&loaded);
            return -1;
        }

        if (numbers_push(&loaded, &value) != 0) {
            set_error(error, error_size, "не хватило памяти для чтения файла");
            fclose(file);
            numbers_free(&loaded);
            return -1;
        }
    }

    if (ferror(file)) {
        set_error(error, error_size, "ошибка чтения файла \"%s\"", path);
        fclose(file);
        numbers_free(&loaded);
        return -1;
    }

    fclose(file);

    if (loaded.count == 0) {
        set_error(error, error_size, "файл \"%s\" пуст", path);
        numbers_free(&loaded);
        return -1;
    }

    numbers_free(list);
    *list = loaded;
    return 0;
}

void report_init(Report *report)
{
    if (!report)
        return;
    report->lines = NULL;
    report->count = 0;
    report->capacity = 0;
}

void report_free(Report *report)
{
    if (!report)
        return;
    for (size_t i = 0; i < report->count; i++)
        free(report->lines[i]);
    free(report->lines);
    report_init(report);
}

static int report_push_line(Report *report, char *line)
{
    if (report->count == report->capacity) {
        size_t next_capacity = report->capacity ? report->capacity * 2 : 16;
        char **next_lines = realloc(report->lines,
                                    next_capacity * sizeof *next_lines);
        if (!next_lines) {
            free(line);
            return -1;
        }
        report->lines = next_lines;
        report->capacity = next_capacity;
    }

    report->lines[report->count++] = line;
    return 0;
}

int report_add(Report *report, const char *format, ...)
{
    if (!report || !format)
        return -1;

    va_list args;
    va_list copy;

    va_start(args, format);
    va_copy(copy, args);
    int needed = vsnprintf(NULL, 0, format, args);
    va_end(args);

    if (needed < 0) {
        va_end(copy);
        return -1;
    }

    char *line = malloc((size_t)needed + 1);
    if (!line) {
        va_end(copy);
        return -1;
    }

    vsnprintf(line, (size_t)needed + 1, format, copy);
    va_end(copy);

    return report_push_line(report, line);
}

int report_save(const Report *report, const char *path,
                const NumberList *numbers, char *error, size_t error_size)
{
    if (error && error_size)
        error[0] = '\0';
    if (!report || !path) {
        set_error(error, error_size, "не задан отчёт или файл");
        return -1;
    }

    FILE *file = fopen(path, "w");
    if (!file) {
        set_error(error, error_size, "не удалось создать файл \"%s\"", path);
        return -1;
    }

    fprintf(file, "ОТЧЁТ: БОЛЬШИЕ ЧИСЛА (вариант 30)\n");
    fprintf(file, "======================================\n\n");

    fprintf(file, "Чисел в numbers.txt: %zu\n",
            numbers ? numbers->count : (size_t)0);

    if (numbers) {
        char buffer[BN_MAX_DIGITS + 2];
        for (size_t i = 0; i < numbers->count; i++) {
            bn_to_string(&numbers->items[i], buffer, sizeof buffer);
            fprintf(file, "  %3zu: %s\n", i + 1, buffer);
        }
    }

    fprintf(file, "\nРезультаты работы:\n");
    if (report->count == 0)
        fprintf(file, "  (операции не выполнялись)\n");
    else
        for (size_t i = 0; i < report->count; i++)
            fprintf(file, "%s\n", report->lines[i]);

    fprintf(file, "\nОтчёт сформирован программой bignum.\n");

    if (fclose(file) != 0) {
        set_error(error, error_size, "ошибка записи файла \"%s\"", path);
        return -1;
    }
    return 0;
}
