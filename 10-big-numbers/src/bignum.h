#ifndef BIGNUM_H
#define BIGNUM_H

#define MAX_DIGITS 500

/* Длинное число: цифры лежат задом наперёд, digit[0] - единицы */
typedef struct {
    int sign;              /* -1, 0 или 1 */
    int len;               /* сколько цифр в числе */
    int digit[MAX_DIGITS];
} BigNum;

/* Во всех функциях: 1 - всё хорошо, 0 - ошибка */
int bn_from_string(const char *s, BigNum *n);
int bn_from_int(int x, BigNum *n);
void bn_to_string(const BigNum *n, char *buf);

int bn_add(const BigNum *a, const BigNum *b, BigNum *res);
int bn_sub(const BigNum *a, const BigNum *b, BigNum *res);
int bn_mul(const BigNum *a, const BigNum *b, BigNum *res);
int bn_div_small(const BigNum *a, int d, BigNum *q, int *rest);

int bn_factorial(int n, BigNum *res);
int bn_fibonacci(int n, BigNum *res);

#endif
