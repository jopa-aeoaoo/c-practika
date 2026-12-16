#include "bignum.h"

#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

static void bn_trim(BigNum *number)
{
    while (number->len > 1 && number->digit[number->len - 1] == 0)
        number->len--;
    if (number->len == 1 && number->digit[0] == 0)
        number->sign = 0;
}

void bn_init(BigNum *number)
{
    if (!number)
        return;
    number->sign = 0;
    number->len = 1;
    number->digit[0] = 0;
}

int bn_is_zero(const BigNum *number)
{
    return number != NULL && number->sign == 0;
}

int bn_from_string(const char *text, BigNum *out)
{
    if (!text || !out)
        return -1;

    const unsigned char *p = (const unsigned char *)text;
    while (*p && isspace(*p))
        p++;

    int sign = 1;
    if (*p == '+' || *p == '-') {
        if (*p == '-')
            sign = -1;
        p++;
    }

    const unsigned char *start = p;
    while (*p && isdigit(*p))
        p++;

    size_t count = (size_t)(p - start);
    if (count == 0 || count > BN_MAX_DIGITS)
        return -1;

    while (*p && isspace(*p))
        p++;
    if (*p != '\0')
        return -1;

    bn_init(out);
    for (size_t i = 0; i < count; i++)
        out->digit[i] = (unsigned char)(start[count - 1 - i] - '0');
    out->len = count;
    out->sign = sign;
    bn_trim(out);
    return 0;
}

int bn_from_int(long long value, BigNum *out)
{
    char buffer[32];
    int written = snprintf(buffer, sizeof buffer, "%lld", value);
    if (written < 0 || (size_t)written >= sizeof buffer)
        return -1;
    return bn_from_string(buffer, out);
}

void bn_to_string(const BigNum *number, char *buffer, size_t buffer_size)
{
    if (!buffer || buffer_size == 0)
        return;
    if (!number) {
        buffer[0] = '\0';
        return;
    }

    size_t pos = 0;
    if (number->sign < 0 && pos + 1 < buffer_size)
        buffer[pos++] = '-';

    for (size_t i = number->len; i > 0 && pos + 1 < buffer_size; i--)
        buffer[pos++] = (char)('0' + number->digit[i - 1]);

    buffer[pos] = '\0';
}

int bn_cmp_abs(const BigNum *a, const BigNum *b)
{
    if (a->len != b->len)
        return a->len < b->len ? -1 : 1;

    for (size_t i = a->len; i > 0; i--) {
        if (a->digit[i - 1] != b->digit[i - 1])
            return a->digit[i - 1] < b->digit[i - 1] ? -1 : 1;
    }
    return 0;
}

int bn_cmp(const BigNum *a, const BigNum *b)
{
    if (a->sign != b->sign)
        return a->sign < b->sign ? -1 : 1;
    if (a->sign == 0)
        return 0;
    if (a->sign > 0)
        return bn_cmp_abs(a, b);
    return -bn_cmp_abs(a, b);
}

static int bn_add_abs(const BigNum *a, const BigNum *b, BigNum *out)
{
    BigNum result;
    bn_init(&result);

    size_t max_len = a->len > b->len ? a->len : b->len;
    int carry = 0;

    for (size_t i = 0; i < max_len; i++) {
        int sum = carry;
        if (i < a->len)
            sum += a->digit[i];
        if (i < b->len)
            sum += b->digit[i];
        result.digit[i] = (unsigned char)(sum % 10);
        carry = sum / 10;
    }

    result.len = max_len;
    if (carry) {
        if (result.len >= BN_MAX_DIGITS)
            return -1;
        result.digit[result.len++] = (unsigned char)carry;
    }

    result.sign = 1;
    bn_trim(&result);
    *out = result;
    return 0;
}

static int bn_sub_abs(const BigNum *a, const BigNum *b, BigNum *out)
{
    BigNum result;
    bn_init(&result);

    int borrow = 0;
    for (size_t i = 0; i < a->len; i++) {
        int diff = a->digit[i] - borrow;
        if (i < b->len)
            diff -= b->digit[i];
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digit[i] = (unsigned char)diff;
    }

    result.len = a->len;
    result.sign = 1;
    bn_trim(&result);
    *out = result;
    return 0;
}

int bn_add(const BigNum *a, const BigNum *b, BigNum *out)
{
    if (!a || !b || !out)
        return -1;
    if (a->sign == 0) {
        *out = *b;
        return 0;
    }
    if (b->sign == 0) {
        *out = *a;
        return 0;
    }

    if (a->sign == b->sign) {
        if (bn_add_abs(a, b, out) != 0)
            return -1;
        out->sign = a->sign;
        return 0;
    }

    int cmp = bn_cmp_abs(a, b);
    if (cmp == 0) {
        bn_init(out);
        return 0;
    }
    if (cmp > 0) {
        bn_sub_abs(a, b, out);
        out->sign = a->sign;
    } else {
        bn_sub_abs(b, a, out);
        out->sign = b->sign;
    }
    return 0;
}

int bn_sub(const BigNum *a, const BigNum *b, BigNum *out)
{
    if (!a || !b || !out)
        return -1;

    BigNum negated = *b;
    negated.sign = -negated.sign;
    return bn_add(a, &negated, out);
}

int bn_mul(const BigNum *a, const BigNum *b, BigNum *out)
{
    if (!a || !b || !out)
        return -1;
    if (a->sign == 0 || b->sign == 0) {
        bn_init(out);
        return 0;
    }
    if (a->len + b->len > BN_MAX_DIGITS)
        return -1;

    BigNum result;
    size_t result_len = a->len + b->len;
    memset(result.digit, 0, result_len * sizeof result.digit[0]);
    result.len = result_len;
    result.sign = 1;

    for (size_t i = 0; i < a->len; i++) {
        unsigned carry = 0;
        for (size_t j = 0; j < b->len; j++) {
            unsigned current = result.digit[i + j]
                             + (unsigned)a->digit[i] * (unsigned)b->digit[j]
                             + carry;
            result.digit[i + j] = (unsigned char)(current % 10);
            carry = current / 10;
        }

        size_t k = i + b->len;
        while (carry) {
            if (k >= result.len)
                return -1;
            unsigned current = result.digit[k] + carry;
            result.digit[k] = (unsigned char)(current % 10);
            carry = current / 10;
            k++;
        }
    }

    bn_trim(&result);
    result.sign = a->sign * b->sign;
    *out = result;
    return 0;
}

int bn_div_small(const BigNum *a, long long divisor,
                 BigNum *quotient, long long *remainder)
{
    if (!a || !quotient || !remainder || divisor == 0)
        return -1;

    unsigned long long d;
    if (divisor < 0)
        d = (unsigned long long)(-(divisor + 1)) + 1ULL;
    else
        d = (unsigned long long)divisor;

    if (d > (unsigned long long)INT_MAX)
        return -1;

    BigNum result;
    bn_init(&result);

    unsigned long long rest = 0;
    for (size_t i = a->len; i > 0; i--) {
        rest = rest * 10 + a->digit[i - 1];
        result.digit[i - 1] = (unsigned char)(rest / d);
        rest %= d;
    }

    result.len = a->len;
    result.sign = a->sign * (divisor < 0 ? -1 : 1);
    bn_trim(&result);

    *quotient = result;
    *remainder = a->sign < 0 ? -(long long)rest : (long long)rest;
    return 0;
}

int bn_factorial(int n, BigNum *out)
{
    if (!out || n < 0 || n > 100)
        return -1;

    BigNum result;
    if (bn_from_int(1, &result) != 0)
        return -1;

    for (int i = 2; i <= n; i++) {
        BigNum factor;
        BigNum next;
        if (bn_from_int(i, &factor) != 0)
            return -1;
        if (bn_mul(&result, &factor, &next) != 0)
            return -1;
        result = next;
    }

    *out = result;
    return 0;
}

int bn_fibonacci(int n, BigNum *out)
{
    if (!out || n < 0 || n > 1000)
        return -1;

    BigNum previous;
    BigNum current;
    if (bn_from_int(0, &previous) != 0 || bn_from_int(1, &current) != 0)
        return -1;

    if (n == 0) {
        *out = previous;
        return 0;
    }

    for (int i = 1; i < n; i++) {
        BigNum next;
        if (bn_add(&previous, &current, &next) != 0)
            return -1;
        previous = current;
        current = next;
    }

    *out = current;
    return 0;
}
