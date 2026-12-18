#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "bignum.h"

/* Убираем ведущие нули. Если получился 0 - знак тоже обнуляем */
static void trim(BigNum *n) {
    while (n->len > 1 && n->digit[n->len - 1] == 0) {
        n->len--;
    }
    if (n->len == 1 && n->digit[0] == 0) {
        n->sign = 0;
    }
}

/* Сравниваем числа без учёта знака: -1 (a меньше), 0 (равны), 1 (a больше) */
static int cmp_abs(const BigNum *a, const BigNum *b) {
    if (a->len != b->len) {
        return a->len < b->len ? -1 : 1;
    }
    for (int i = a->len - 1; i >= 0; i--) {
        if (a->digit[i] != b->digit[i]) {
            return a->digit[i] < b->digit[i] ? -1 : 1;
        }
    }
    return 0;
}

/* Строка -> число. Можно со знаком + или -, остальное только цифры */
int bn_from_string(const char *s, BigNum *n) {
    int sign = 1;
    int start = 0;

    if (s[0] == '-' || s[0] == '+') {
        if (s[0] == '-') {
            sign = -1;
        }
        start = 1;
    }

    int count = (int)strlen(s) - start;
    if (count < 1 || count > MAX_DIGITS) {
        return 0;
    }
    for (int i = start; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    /* последний символ строки - это единицы */
    for (int i = 0; i < count; i++) {
        n->digit[i] = s[start + count - 1 - i] - '0';
    }
    n->len = count;
    n->sign = sign;
    trim(n);
    return 1;
}

int bn_from_int(int x, BigNum *n) {
    char buf[20];
    sprintf(buf, "%d", x);
    return bn_from_string(buf, n);
}

/* Число -> строка. buf должен быть не меньше MAX_DIGITS + 2 */
void bn_to_string(const BigNum *n, char *buf) {
    int pos = 0;
    if (n->sign < 0) {
        buf[pos++] = '-';
    }
    for (int i = n->len - 1; i >= 0; i--) {
        buf[pos++] = '0' + n->digit[i];
    }
    buf[pos] = '\0';
}

/* Сложение столбиком, знаки не учитываем */
static int add_abs(const BigNum *a, const BigNum *b, BigNum *res) {
    int max = a->len > b->len ? a->len : b->len;
    int carry = 0;

    for (int i = 0; i < max; i++) {
        int sum = carry;
        if (i < a->len) {
            sum += a->digit[i];
        }
        if (i < b->len) {
            sum += b->digit[i];
        }
        res->digit[i] = sum % 10;
        carry = sum / 10;
    }

    res->len = max;
    if (carry) {
        if (max == MAX_DIGITS) {
            return 0;
        }
        res->digit[max] = carry;
        res->len++;
    }
    res->sign = 1;
    return 1;
}

/* Вычитание столбиком, знаки не учитываем. Модуль a должен быть >= модуля b */
static void sub_abs(const BigNum *a, const BigNum *b, BigNum *res) {
    int borrow = 0;

    for (int i = 0; i < a->len; i++) {
        int diff = a->digit[i] - borrow;
        if (i < b->len) {
            diff -= b->digit[i];
        }
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        res->digit[i] = diff;
    }

    res->len = a->len;
    res->sign = 1;
    trim(res);
}

int bn_add(const BigNum *a, const BigNum *b, BigNum *res) {
    if (a->sign == 0) {
        *res = *b;
        return 1;
    }
    if (b->sign == 0) {
        *res = *a;
        return 1;
    }

    /* одинаковые знаки - просто складываем, знак остаётся */
    if (a->sign == b->sign) {
        if (!add_abs(a, b, res)) {
            return 0;
        }
        res->sign = a->sign;
        return 1;
    }

    /* разные знаки - из большего модуля вычитаем меньший */
    int c = cmp_abs(a, b);
    if (c == 0) {
        return bn_from_int(0, res);
    }
    if (c > 0) {
        sub_abs(a, b, res);
        res->sign = a->sign;
    } else {
        sub_abs(b, a, res);
        res->sign = b->sign;
    }
    return 1;
}

/* a - b то же самое, что a + (-b) */
int bn_sub(const BigNum *a, const BigNum *b, BigNum *res) {
    BigNum minus_b = *b;
    minus_b.sign = -minus_b.sign;
    return bn_add(a, &minus_b, res);
}

/* Умножение столбиком */
int bn_mul(const BigNum *a, const BigNum *b, BigNum *res) {
    int len = a->len + b->len;
    if (len > MAX_DIGITS) {
        return 0;
    }

    BigNum r;
    for (int i = 0; i < len; i++) {
        r.digit[i] = 0;
    }

    /* цифра a[i] * цифра b[j] попадает в разряд i + j */
    for (int i = 0; i < a->len; i++) {
        for (int j = 0; j < b->len; j++) {
            r.digit[i + j] += a->digit[i] * b->digit[j];
        }
    }

    /* переносим десятки в следующий разряд */
    for (int i = 0; i < len - 1; i++) {
        r.digit[i + 1] += r.digit[i] / 10;
        r.digit[i] %= 10;
    }

    r.len = len;
    r.sign = a->sign * b->sign;
    trim(&r);
    *res = r;
    return 1;
}

/* Деление на короткое число. q - частное, rest - остаток (знак как у a) */
int bn_div_small(const BigNum *a, int d, BigNum *q, int *rest) {
    if (d == 0) {
        return 0;
    }
    int abs_d = d < 0 ? -d : d;

    BigNum r = *a;
    long long cur = 0;

    /* идём от старших цифр к младшим */
    for (int i = a->len - 1; i >= 0; i--) {
        cur = cur * 10 + a->digit[i];
        r.digit[i] = (int)(cur / abs_d);
        cur = cur % abs_d;
    }

    r.sign = a->sign * (d < 0 ? -1 : 1);
    trim(&r);
    *q = r;
    *rest = a->sign < 0 ? -(int)cur : (int)cur;
    return 1;
}

int bn_factorial(int n, BigNum *res) {
    if (n < 0 || n > 100) {
        return 0;
    }
    bn_from_int(1, res);
    for (int i = 2; i <= n; i++) {
        BigNum f;
        bn_from_int(i, &f);
        if (!bn_mul(res, &f, res)) {
            return 0;
        }
    }
    return 1;
}

/* F(0) = 0, F(1) = 1, дальше каждое число - сумма двух предыдущих */
int bn_fibonacci(int n, BigNum *res) {
    if (n < 0 || n > 1000) {
        return 0;
    }
    BigNum a, b, c;
    bn_from_int(0, &a);
    bn_from_int(1, &b);
    for (int i = 0; i < n; i++) {
        bn_add(&a, &b, &c);
        a = b;
        b = c;
    }
    *res = a;
    return 1;
}
