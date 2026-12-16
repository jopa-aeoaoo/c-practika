#ifndef FILEIO_H
#define FILEIO_H

#include <stddef.h>

#include "bignum.h"

typedef struct {
    BigNum *items;
    size_t count;
    size_t capacity;
} NumberList;

typedef struct {
    char **lines;
    size_t count;
    size_t capacity;
} Report;

void numbers_init(NumberList *list);
void numbers_free(NumberList *list);
int numbers_load(const char *path, NumberList *list,
                 char *error, size_t error_size);
int numbers_push(NumberList *list, const BigNum *value);

void report_init(Report *report);
void report_free(Report *report);
int report_add(Report *report, const char *format, ...);
int report_save(const Report *report, const char *path,
                const NumberList *numbers, char *error, size_t error_size);

#endif
