#ifndef VECTOR_H
#define VECTOR_H

#include <stddef.h>

typedef struct dynarr
{
    size_t len;
    size_t capacity;
    char *ptr;
} dynarr;

int dynarr_init(dynarr *arr, size_t initial_cap);
int dyn_push(dynarr *arr, const char *s, size_t len);
void free_dynarr(dynarr *arr);

#endif
