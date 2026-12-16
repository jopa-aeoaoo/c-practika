#include "menu.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bignum.h"
#include "fileio.h"

#define MENU_WIDTH 46

static int read_line(const char *prompt, char *buffer, size_t size)
{
    if (prompt) {
        fputs(prompt, stdout);
        fflush(stdout);
    }

    if (!fgets(buffer, (int)size, stdin))
        return -1;

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    } else if (length > 0) {
        buffer[length - 1] = '\0';
    }

    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\r')
        buffer[length - 1] = '\0';

    return 0;
}

static int ask_int(const char *prompt, long minimum, long maximum, long *value)
{
    char buffer[128];

    for (;;) {
        if (read_line(prompt, buffer, sizeof buffer) != 0)
            return -1;

        if (buffer[0] == '\0') {
            printf("Ошибка: пустой ввод. Введите целое число.\n");
            continue;
        }

        errno = 0;
        char *end = NULL;
        long parsed = strtol(buffer, &end, 10);

        while (end && *end && isspace((unsigned char)*end))
            end++;

        if (errno != 0 || end == buffer || (end && *end != '\0')) {
            printf("Ошибка: \"%s\" — это не целое число.\n", buffer);
            continue;
        }
        if (parsed < minimum || parsed > maximum) {
            printf("Ошибка: число должно быть от %ld до %ld.\n",
                   minimum, maximum);
            continue;
        }

        *value = parsed;
        return 0;
    }
}

static int ask_bignum(const char *prompt, BigNum *out)
{
    char buffer[BN_MAX_DIGITS + 64];

    for (;;) {
        if (read_line(prompt, buffer, sizeof buffer) != 0)
            return -1;

        if (buffer[0] == '\0')
            return -1;

        if (bn_from_string(buffer, out) == 0)
            return 0;

        printf("Ошибка: \"%.60s%s\" — не целое число. "
               "Допустимы только цифры и знак + или -.\n",
               buffer, strlen(buffer) > 60 ? "..." : "");
    }
}

static int ask_yes_no(const char *prompt)
{
    char buffer[32];
    if (read_line(prompt, buffer, sizeof buffer) != 0)
        return 0;
    return buffer[0] == 'y' || buffer[0] == 'Y'
        || strcmp(buffer, "д") == 0 || strcmp(buffer, "Д") == 0
        || strcmp(buffer, "да") == 0 || strcmp(buffer, "Да") == 0;
}

static void print_big(const char *label, const BigNum *number)
{
    char buffer[BN_MAX_DIGITS + 2];
    bn_to_string(number, buffer, sizeof buffer);
    printf("%s%s\n", label, buffer);
}

static void print_and_report(Report *report, const char *label,
                             const BigNum *number)
{
    char buffer[BN_MAX_DIGITS + 2];
    bn_to_string(number, buffer, sizeof buffer);
    printf("%s%s\n", label, buffer);
    report_add(report, "%s%s", label, buffer);
}

static size_t display_width(const char *text)
{
    size_t width = 0;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        if ((*p & 0xC0) != 0x80)
            width++;
    }
    return width;
}

static void menu_line(const char *text)
{
    size_t width = display_width(text);
    printf("║%s", text);
    for (size_t i = width; i < MENU_WIDTH; i++)
        putchar(' ');
    printf("║\n");
}

static void menu_border(const char *left, const char *right)
{
    printf("%s", left);
    for (int i = 0; i < MENU_WIDTH; i++)
        printf("═");
    printf("%s\n", right);
}

static void print_menu(void)
{
    menu_border("╔", "╗");
    menu_line("        БОЛЬШИЕ ЧИСЛА — вариант 30");
    menu_border("╠", "╣");
    menu_line("  1. Показать числа из numbers.txt");
    menu_line("  2. Сложение");
    menu_line("  3. Вычитание");
    menu_line("  4. Умножение");
    menu_line("  5. Деление на короткое число");
    menu_line("  6. Факториал (до 100)");
    menu_line("  7. Числа Фибоначчи (до 1000)");
    menu_line("  8. Проверка на маленьких числах");
    menu_line("  9. Сохранить отчёт в out.txt");
    menu_line("  0. Выход");
    menu_border("╚", "╝");
}

static void show_numbers(const NumberList *list)
{
    if (list->count == 0) {
        printf("Список пуст: numbers.txt не загружен или в нём нет чисел.\n");
        return;
    }

    char buffer[BN_MAX_DIGITS + 2];
    printf("Чисел в файле: %zu\n", list->count);
    for (size_t i = 0; i < list->count; i++) {
        bn_to_string(&list->items[i], buffer, sizeof buffer);
        printf("  %3zu. %s\n", i + 1, buffer);
    }
}

static int pick_operands(const NumberList *list, BigNum *a, BigNum *b)
{
    if (list->count >= 2) {
        printf("В файле %zu чисел. Первые два:\n", list->count);
        print_big("  a = ", &list->items[0]);
        print_big("  b = ", &list->items[1]);

        if (ask_yes_no("Использовать их? [y/N]: ")) {
            *a = list->items[0];
            *b = list->items[1];
            return 0;
        }
    }

    printf("Введите числа вручную (Enter — отмена).\n");
    if (ask_bignum("a = ", a) != 0)
        return -1;
    if (ask_bignum("b = ", b) != 0)
        return -1;
    return 0;
}

static void do_add(const NumberList *list, Report *report)
{
    BigNum a, b, result;

    if (pick_operands(list, &a, &b) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (bn_add(&a, &b, &result) != 0) {
        printf("Ошибка: результат слишком большой.\n");
        return;
    }

    report_add(report, "\n[сложение]");
    print_and_report(report, "a = ", &a);
    print_and_report(report, "b = ", &b);
    print_and_report(report, "a + b = ", &result);
}

static void do_sub(const NumberList *list, Report *report)
{
    BigNum a, b, result;

    if (pick_operands(list, &a, &b) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (bn_sub(&a, &b, &result) != 0) {
        printf("Ошибка: результат слишком большой.\n");
        return;
    }

    report_add(report, "\n[вычитание]");
    print_and_report(report, "a = ", &a);
    print_and_report(report, "b = ", &b);
    print_and_report(report, "a - b = ", &result);
}

static void do_mul(const NumberList *list, Report *report)
{
    BigNum a, b, result;

    if (pick_operands(list, &a, &b) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (bn_mul(&a, &b, &result) != 0) {
        printf("Ошибка: результат слишком большой.\n");
        return;
    }

    report_add(report, "\n[умножение]");
    print_and_report(report, "a = ", &a);
    print_and_report(report, "b = ", &b);
    print_and_report(report, "a * b = ", &result);
}

static void do_div(const NumberList *list, Report *report)
{
    BigNum a, quotient;
    long divisor;
    long long remainder;

    if (list->count >= 1) {
        print_big("Первое число из файла: ", &list->items[0]);
        if (ask_yes_no("Использовать его как делимое? [y/N]: ")) {
            a = list->items[0];
        } else if (ask_bignum("Делимое: ", &a) != 0) {
            printf("Отменено.\n");
            return;
        }
    } else if (ask_bignum("Делимое: ", &a) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (ask_int("Делитель (|d| <= 2000000000, не 0): ",
                -2000000000L, 2000000000L, &divisor) != 0) {
        printf("Отменено.\n");
        return;
    }
    if (divisor == 0) {
        printf("Ошибка: деление на ноль.\n");
        return;
    }

    if (bn_div_small(&a, (long long)divisor, &quotient, &remainder) != 0) {
        printf("Ошибка деления.\n");
        return;
    }

    report_add(report, "\n[деление]");
    print_and_report(report, "Делимое: ", &a);
    printf("Делитель: %ld\n", divisor);
    report_add(report, "Делитель: %ld", divisor);
    print_and_report(report, "Частное: ", &quotient);
    printf("Остаток: %lld\n", remainder);
    report_add(report, "Остаток: %lld", remainder);
}

static void do_factorial(Report *report)
{
    long n;
    BigNum result;
    char label[64];

    if (ask_int("n (0..100): ", 0, 100, &n) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (bn_factorial((int)n, &result) != 0) {
        printf("Ошибка вычисления факториала.\n");
        return;
    }

    snprintf(label, sizeof label, "%ld! = ", n);
    report_add(report, "\n[факториал]");
    print_and_report(report, label, &result);
    printf("Длина: %zu цифр\n", result.len);
    report_add(report, "Длина: %zu цифр", result.len);
}

static void do_fibonacci(Report *report)
{
    long n;
    BigNum result;
    char label[64];

    if (ask_int("n (0..1000): ", 0, 1000, &n) != 0) {
        printf("Отменено.\n");
        return;
    }

    if (bn_fibonacci((int)n, &result) != 0) {
        printf("Ошибка вычисления числа Фибоначчи.\n");
        return;
    }

    snprintf(label, sizeof label, "Фибоначчи(%ld) = ", n);
    report_add(report, "\n[Фибоначчи]");
    print_and_report(report, label, &result);
}

static void save_report(Report *report, const NumberList *list,
                        const char *path, int quiet)
{
    char error[256];

    if (report_save(report, path, list, error, sizeof error) != 0) {
        printf("Не удалось сохранить отчёт: %s\n", error);
        return;
    }

    if (!quiet)
        printf("Отчёт сохранён в \"%s\" (%zu строк).\n", path, report->count);
}

int menu_run(const char *numbers_path, const char *report_path)
{
    NumberList list;
    Report report;
    char error[256];

    numbers_init(&list);
    report_init(&report);

    printf("Загрузка чисел из \"%s\"...\n", numbers_path);
    if (numbers_load(numbers_path, &list, error, sizeof error) != 0) {
        printf("Предупреждение: %s\n", error);
        printf("Меню продолжит работу, но операции из файла будут недоступны.\n\n");
    } else {
        printf("Загружено чисел: %zu\n\n", list.count);
    }

    int running = 1;
    while (running) {
        print_menu();

        long choice;
        if (ask_int("Выбор: ", 0, 9, &choice) != 0) {
            printf("\nВвод завершён.\n");
            break;
        }

        switch (choice) {
        case 1:
            show_numbers(&list);
            break;
        case 2:
            do_add(&list, &report);
            break;
        case 3:
            do_sub(&list, &report);
            break;
        case 4:
            do_mul(&list, &report);
            break;
        case 5:
            do_div(&list, &report);
            break;
        case 6:
            do_factorial(&report);
            break;
        case 7:
            do_fibonacci(&report);
            break;
        case 8:
            run_selftest();
            break;
        case 9:
            save_report(&report, &list, report_path, 0);
            break;
        case 0:
            running = 0;
            break;
        default:
            break;
        }

        printf("\n");
    }

    if (report.count > 0)
        save_report(&report, &list, report_path, 0);
    else
        printf("Операции не выполнялись, отчёт не создан.\n");

    numbers_free(&list);
    report_free(&report);
    return 0;
}

int menu_demo(const char *numbers_path, const char *report_path)
{
    NumberList list;
    Report report;
    char error[256];

    numbers_init(&list);
    report_init(&report);

    printf("=== ДЕМОНСТРАЦИЯ: БОЛЬШИЕ ЧИСЛА (вариант 30) ===\n\n");

    if (numbers_load(numbers_path, &list, error, sizeof error) != 0) {
        printf("Файл \"%s\": %s\n", numbers_path, error);
        printf("Для демонстрации взяты числа по умолчанию.\n\n");
    } else {
        printf("Файл \"%s\": чисел %zu\n\n", numbers_path, list.count);
    }

    BigNum a, b, result;
    if (list.count >= 2) {
        a = list.items[0];
        b = list.items[1];
    } else {
        bn_from_string("12345678901234567890", &a);
        bn_from_string("98765432109876543210", &b);
    }

    print_big("a = ", &a);
    print_big("b = ", &b);

    if (bn_add(&a, &b, &result) == 0)
        print_and_report(&report, "a + b = ", &result);

    if (bn_sub(&a, &b, &result) == 0)
        print_and_report(&report, "a - b = ", &result);

    if (bn_mul(&a, &b, &result) == 0)
        print_and_report(&report, "a * b = ", &result);

    long long remainder;
    if (bn_div_small(&a, 7, &result, &remainder) == 0) {
        print_and_report(&report, "a / 7 = ", &result);
        printf("Остаток: %lld\n", remainder);
        report_add(&report, "Остаток: %lld", remainder);
    }

    if (bn_factorial(50, &result) == 0) {
        print_and_report(&report, "50! = ", &result);
        printf("Длина: %zu цифр\n", result.len);
        report_add(&report, "Длина: %zu цифр", result.len);
    }

    if (bn_fibonacci(100, &result) == 0)
        print_and_report(&report, "Фибоначчи(100) = ", &result);

    printf("\n");
    save_report(&report, &list, report_path, 0);

    numbers_free(&list);
    report_free(&report);
    return 0;
}

static int selftest_failures = 0;

static void check_big(const char *name, const BigNum *value,
                      const char *expected)
{
    char buffer[BN_MAX_DIGITS + 2];
    bn_to_string(value, buffer, sizeof buffer);

    if (strcmp(buffer, expected) == 0) {
        printf("  [ OK ] %s = %s\n", name, buffer);
    } else {
        printf("  [FAIL] %s: получилось %s, ожидалось %s\n",
               name, buffer, expected);
        selftest_failures++;
    }
}

static void check_remainder(const char *name, long long actual,
                            long long expected)
{
    if (actual == expected) {
        printf("  [ OK ] %s = %lld\n", name, actual);
    } else {
        printf("  [FAIL] %s: получилось %lld, ожидалось %lld\n",
               name, actual, expected);
        selftest_failures++;
    }
}

static void check_bad_parse(const char *text)
{
    BigNum value;
    if (bn_from_string(text, &value) != 0) {
        printf("  [ OK ] строка \"%s\" отклонена\n", text);
    } else {
        printf("  [FAIL] строка \"%s\" должна была быть отклонена\n", text);
        selftest_failures++;
    }
}

int run_selftest(void)
{
    selftest_failures = 0;
    printf("Проверка на маленьких числах\n");
    printf("----------------------------\n");

    BigNum a, b, result;
    long long remainder;

    if (bn_from_string("000123", &a) == 0)
        check_big("разбор \"000123\"", &a, "123");
    else {
        printf("  [FAIL] не удалось разобрать \"000123\"\n");
        selftest_failures++;
    }

    check_bad_parse("");
    check_bad_parse("+");
    check_bad_parse("-");
    check_bad_parse("12a");
    check_bad_parse("1 2");
    check_bad_parse("--5");

    bn_from_int(2, &a);
    bn_from_int(2, &b);
    bn_add(&a, &b, &result);
    check_big("2 + 2", &result, "4");

    bn_from_string("99999999999999999999", &a);
    bn_from_int(1, &b);
    bn_add(&a, &b, &result);
    check_big("99999999999999999999 + 1", &result,
              "100000000000000000000");

    bn_from_int(10, &a);
    bn_from_int(3, &b);
    bn_sub(&a, &b, &result);
    check_big("10 - 3", &result, "7");

    bn_from_int(3, &a);
    bn_from_int(10, &b);
    bn_sub(&a, &b, &result);
    check_big("3 - 10", &result, "-7");

    bn_from_int(123456789, &a);
    bn_from_int(987654321, &b);
    bn_mul(&a, &b, &result);
    check_big("123456789 * 987654321", &result,
              "121932631112635269");

    bn_from_int(100, &a);
    bn_div_small(&a, 7, &result, &remainder);
    check_big("100 / 7 (частное)", &result, "14");
    check_remainder("100 / 7 (остаток)", remainder, 2);

    bn_from_int(-100, &a);
    bn_div_small(&a, 7, &result, &remainder);
    check_big("-100 / 7 (частное)", &result, "-14");
    check_remainder("-100 / 7 (остаток)", remainder, -2);

    if (bn_div_small(&a, 0, &result, &remainder) != 0) {
        printf("  [ OK ] деление на ноль отклонено\n");
    } else {
        printf("  [FAIL] деление на ноль не было отклонено\n");
        selftest_failures++;
    }

    bn_factorial(50, &result);
    check_big("50!", &result,
              "30414093201713378043612608166064768844377641568960512000000000000");

    bn_fibonacci(100, &result);
    check_big("Фибоначчи(100)", &result,
              "354224848179261915075");

    bn_factorial(19, &a);
    bn_from_int(20, &b);
    bn_mul(&a, &b, &result);
    bn_factorial(20, &a);
    check_big("19! * 20 = 20!", &result, "2432902008176640000");

    printf("\nИтог: %s\n", selftest_failures == 0
           ? "все проверки пройдены"
           : "есть ошибки");
    return selftest_failures == 0 ? 0 : 1;
}
