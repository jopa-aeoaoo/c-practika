#include <stdio.h>
#include <string.h>

#include "fileio.h"
#include "menu.h"

static void usage(const char *program)
{
    printf("Использование: %s [опция]\n\n", program);
    printf("Без опций запускается интерактивное меню.\n\n");
    printf("Опции:\n");
    printf("  --demo [out.txt]     выполнить демонстрацию и сохранить отчёт\n");
    printf("  --selftest           проверить арифметику на маленьких числах\n");
    printf("  --validate FILE      проверить файл с числами\n");
    printf("  --numbers FILE       взять другой файл с числами\n");
    printf("  --help               показать эту справку\n");
}

int main(int argc, char **argv)
{
    const char *numbers_path = "data/numbers.txt";
    const char *report_path = "out.txt";

    if (argc == 1)
        return menu_run(numbers_path, report_path);

    if (strcmp(argv[1], "--selftest") == 0)
        return run_selftest();

    if (strcmp(argv[1], "--demo") == 0) {
        if (argc >= 3)
            report_path = argv[2];
        return menu_demo(numbers_path, report_path);
    }

    if (strcmp(argv[1], "--validate") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Ошибка: укажите файл для проверки.\n");
            return 2;
        }

        NumberList list;
        char error[256];
        numbers_init(&list);

        if (numbers_load(argv[2], &list, error, sizeof error) != 0) {
            fprintf(stderr, "Ошибка: %s\n", error);
            numbers_free(&list);
            return 1;
        }

        printf("Файл корректен, чисел: %zu\n", list.count);
        numbers_free(&list);
        return 0;
    }

    if (strcmp(argv[1], "--numbers") == 0) {
        if (argc < 3) {
            fprintf(stderr, "Ошибка: укажите файл с числами.\n");
            return 2;
        }
        numbers_path = argv[2];
        if (argc >= 5 && strcmp(argv[3], "--report") == 0)
            report_path = argv[4];
        return menu_run(numbers_path, report_path);
    }

    if (strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
        usage(argv[0]);
        return 0;
    }

    fprintf(stderr, "Неизвестная опция: %s\n", argv[1]);
    usage(argv[0]);
    return 2;
}
