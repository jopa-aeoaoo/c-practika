#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bignum.h"
#include "fileio.h"

#define MAX_NUMBERS 100

static BigNum numbers[MAX_NUMBERS]; /* числа из файла */
static int count = 0;               /* сколько их прочитали */
static FILE *report = NULL;         /* отчёт out.txt */

/* ---------- ввод ---------- */

/* Читаем строку с клавиатуры без перевода строки. 0 - ввод закончился */
static int read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Спрашиваем целое число от min до max, пока не введут нормально */
static int read_int(const char *text, int min, int max, int *value) {
    char line[100];

    while (1) {
        printf("%s", text);
        if (!read_line(line, sizeof(line))) {
            return 0;
        }
        char *end;
        long x = strtol(line, &end, 10);
        if (end == line || *end != '\0') {
            printf("Это не число\n");
        } else if (x < min || x > max) {
            printf("Число должно быть от %d до %d\n", min, max);
        } else {
            *value = (int)x;
            return 1;
        }
    }
}

/* Спрашиваем большое число. Пустая строка - отмена (вернёт 0) */
static int read_bignum(const char *text, BigNum *n) {
    char line[MAX_DIGITS + 10];

    while (1) {
        printf("%s", text);
        if (!read_line(line, sizeof(line)) || line[0] == '\0') {
            return 0;
        }
        if (bn_from_string(line, n)) {
            return 1;
        }
        printf("Это не целое число, нужны только цифры и знак в начале\n");
    }
}

/* Берём два числа: из файла или вводим сами */
static int get_two(BigNum *a, BigNum *b) {
    int from_file = 0;
    if (count >= 2) {
        read_int("Взять первые два числа из файла? (1 - да, 0 - нет): ", 0, 1, &from_file);
    }
    if (from_file) {
        *a = numbers[0];
        *b = numbers[1];
        return 1;
    }
    printf("Введите числа (пустая строка - отмена)\n");
    return read_bignum("a = ", a) && read_bignum("b = ", b);
}

/* Берём одно число: из файла или вводим сами */
static int get_one(BigNum *a) {
    int from_file = 0;
    if (count >= 1) {
        read_int("Взять первое число из файла? (1 - да, 0 - нет): ", 0, 1, &from_file);
    }
    if (from_file) {
        *a = numbers[0];
        return 1;
    }
    return read_bignum("Число (пустая строка - отмена): ", a);
}

/* ---------- вывод (и на экран, и в отчёт) ---------- */

static void title(const char *name) {
    printf("\n[%s]\n", name);
    if (report) {
        fprintf(report, "\n[%s]\n", name);
    }
}

static void show(const char *label, const BigNum *n) {
    char buf[MAX_DIGITS + 2];
    bn_to_string(n, buf);
    printf("%s%s\n", label, buf);
    if (report) {
        fprintf(report, "%s%s\n", label, buf);
    }
}

static void show_int(const char *label, int x) {
    printf("%s%d\n", label, x);
    if (report) {
        fprintf(report, "%s%d\n", label, x);
    }
}

/* ---------- операции меню ---------- */

static void show_numbers(void) {
    char buf[MAX_DIGITS + 2];

    if (count == 0) {
        printf("Чисел из файла нет\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        bn_to_string(&numbers[i], buf);
        printf("%d: %s\n", i + 1, buf);
    }
}

/* Сложение, вычитание и умножение отличаются только знаком операции */
static void calc(char op) {
    BigNum a, b, res;
    int ok;

    if (!get_two(&a, &b)) {
        printf("Отменено\n");
        return;
    }
    if (op == '+') {
        ok = bn_add(&a, &b, &res);
    } else if (op == '-') {
        ok = bn_sub(&a, &b, &res);
    } else {
        ok = bn_mul(&a, &b, &res);
    }
    if (!ok) {
        printf("Результат слишком большой\n");
        return;
    }

    char label[] = "a ? b = ";
    label[2] = op;
    title(op == '+' ? "сложение" : op == '-' ? "вычитание" : "умножение");
    show("a = ", &a);
    show("b = ", &b);
    show(label, &res);
}

static void divide(void) {
    BigNum a, q;
    int d, rest;

    if (!get_one(&a)) {
        printf("Отменено\n");
        return;
    }
    if (!read_int("Делитель (не 0, до 1000000000 по модулю): ", -1000000000, 1000000000, &d)) {
        return;
    }
    if (!bn_div_small(&a, d, &q, &rest)) {
        printf("На ноль делить нельзя\n");
        return;
    }

    title("деление");
    show("Делимое: ", &a);
    show_int("Делитель: ", d);
    show("Частное: ", &q);
    show_int("Остаток: ", rest);
}

static void factorial(void) {
    int n;
    BigNum res;

    if (!read_int("n (от 0 до 100): ", 0, 100, &n)) {
        return;
    }
    if (!bn_factorial(n, &res)) {
        printf("Не получилось посчитать\n");
        return;
    }

    char label[20];
    sprintf(label, "%d! = ", n);
    title("факториал");
    show(label, &res);
    show_int("Цифр в числе: ", res.len);
}

static void fibonacci(void) {
    int n;
    BigNum res;

    if (!read_int("n (от 0 до 1000): ", 0, 1000, &n)) {
        return;
    }
    if (!bn_fibonacci(n, &res)) {
        printf("Не получилось посчитать\n");
        return;
    }

    char label[30];
    sprintf(label, "Фибоначчи(%d) = ", n);
    title("Фибоначчи");
    show(label, &res);
}

/* ---------- проверка на маленьких числах ---------- */

static int failed = 0;

static void check_ok(const char *name, int ok) {
    printf("  %s %s\n", ok ? "OK    " : "ОШИБКА", name);
    if (!ok) {
        failed++;
    }
}

/* Сравниваем число с ожидаемой строкой */
static void check(const char *name, const BigNum *n, const char *expected) {
    char buf[MAX_DIGITS + 2];
    bn_to_string(n, buf);
    check_ok(name, strcmp(buf, expected) == 0);
}

static void selftest(void) {
    BigNum a, b, res;
    int rest;

    failed = 0;
    printf("\nПроверка на маленьких числах:\n");

    bn_from_int(2, &a);
    bn_from_int(2, &b);
    bn_add(&a, &b, &res);
    check("2 + 2 = 4", &res, "4");

    bn_from_string("99999999999999999999", &a);
    bn_from_int(1, &b);
    bn_add(&a, &b, &res);
    check("99999999999999999999 + 1", &res, "100000000000000000000");

    bn_from_int(10, &a);
    bn_from_int(3, &b);
    bn_sub(&a, &b, &res);
    check("10 - 3 = 7", &res, "7");
    bn_sub(&b, &a, &res);
    check("3 - 10 = -7", &res, "-7");

    bn_from_int(123456789, &a);
    bn_from_int(987654321, &b);
    bn_mul(&a, &b, &res);
    check("123456789 * 987654321", &res, "121932631112635269");

    bn_from_int(-100, &a);
    bn_div_small(&a, 7, &res, &rest);
    check("-100 / 7 = -14", &res, "-14");
    check_ok("остаток -100 / 7 равен -2", rest == -2);
    check_ok("деление на 0 не проходит", bn_div_small(&a, 0, &res, &rest) == 0);

    bn_factorial(50, &res);
    check("50!", &res, "30414093201713378043612608166064768844377641568960512000000000000");
    bn_fibonacci(100, &res);
    check("Фибоначчи(100)", &res, "354224848179261915075");

    check_ok("строка \"12a\" не число", bn_from_string("12a", &a) == 0);
    check_ok("строка \"--5\" не число", bn_from_string("--5", &a) == 0);
    check_ok("пустая строка не число", bn_from_string("", &a) == 0);

    printf(failed == 0 ? "Всё в порядке\n" : "Есть ошибки!\n");
}

/* ---------- main ---------- */

int main(int argc, char **argv) {
    const char *path = "data/numbers.txt";
    int choice;

    if (argc > 1) {
        path = argv[1];
    }

    count = read_numbers(path, numbers, MAX_NUMBERS);
    if (count < 0) {
        printf("Продолжаем без чисел из файла\n");
        count = 0;
    } else {
        printf("Прочитано чисел: %d\n", count);
    }

    report = fopen("out.txt", "w");
    if (report == NULL) {
        printf("Не получилось создать out.txt, отчёта не будет\n");
    } else {
        fprintf(report, "Отчёт: большие числа\n");
    }

    while (1) {
        printf("\n1. Показать числа из файла\n");
        printf("2. Сложение\n");
        printf("3. Вычитание\n");
        printf("4. Умножение\n");
        printf("5. Деление на короткое число\n");
        printf("6. Факториал\n");
        printf("7. Числа Фибоначчи\n");
        printf("8. Проверка на маленьких числах\n");
        printf("0. Выход\n");

        if (!read_int("Выбор: ", 0, 8, &choice) || choice == 0) {
            break;
        }
        switch (choice) {
            case 1: show_numbers(); break;
            case 2: calc('+'); break;
            case 3: calc('-'); break;
            case 4: calc('*'); break;
            case 5: divide(); break;
            case 6: factorial(); break;
            case 7: fibonacci(); break;
            case 8: selftest(); break;
        }
    }

    if (report != NULL) {
        fclose(report);
        printf("Отчёт сохранён в out.txt\n");
    }
    return 0;
}
