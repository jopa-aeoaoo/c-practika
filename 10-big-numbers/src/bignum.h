#ifndef BIGNUM_H
#define BIGNUM_H

#include <stddef.h>

/*
 * Максимальное количество десятичных цифр в числе.
 * 100! содержит 158 цифр, поэтому запаса с большим избытком хватает.
 */
#define BN_MAX_DIGITS 2048

/*
 * Длинное целое число со знаком.
 * Цифры хранятся в little-endian порядке: digit[0] — единицы,
 * digit[1] — десятки и так далее. sign принимает значения -1, 0, +1.
 */
typedef struct {
    int sign;
    size_t len;
    unsigned char digit[BN_MAX_DIGITS];
} BigNum;

void bn_init(BigNum *number);
int bn_is_zero(const BigNum *number);

/* Разбор строки: необязательный знак, затем только десятичные цифры. */
int bn_from_string(const char *text, BigNum *out);
int bn_from_int(long long value, BigNum *out);
void bn_to_string(const BigNum *number, char *buffer, size_t buffer_size);

int bn_cmp_abs(const BigNum *a, const BigNum *b);
int bn_cmp(const BigNum *a, const BigNum *b);

int bn_add(const BigNum *a, const BigNum *b, BigNum *out);
int bn_sub(const BigNum *a, const BigNum *b, BigNum *out);
int bn_mul(const BigNum *a, const BigNum *b, BigNum *out);

/* Деление на короткое число. Остаток имеет знак делимого, как в C. */
int bn_div_small(const BigNum *a, long long divisor,
                 BigNum *quotient, long long *remainder);

int bn_factorial(int n, BigNum *out);
int bn_fibonacci(int n, BigNum *out);

#endif
