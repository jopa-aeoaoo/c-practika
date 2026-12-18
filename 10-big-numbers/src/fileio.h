#ifndef FILEIO_H
#define FILEIO_H

#include "bignum.h"

/* Читает числа из файла (по одному в строке).
   Возвращает сколько прочитали, или -1 если что-то не так */
int read_numbers(const char *path, BigNum *nums, int max);

#endif
