#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct dynarr
{
    size_t len;
    size_t capacity;
    char *ptr;
} dynarr;

int dynarr_init(dynarr *arr, size_t initial_cap)
{
    arr->len = 0;
    arr->capacity = initial_cap;
    arr->ptr = malloc(arr->capacity);
    return arr->ptr ? 0 : -1;
}

int dyn_push(dynarr *arr, char *s, size_t len)
{

    size_t needed = arr->len + len;

    if (arr->len + len >= arr->capacity)
    {
        size_t newcap = arr->capacity;

        while (newcap < needed)
            newcap *= 2;

        char *tmp = realloc(arr->ptr, newcap);

        if (tmp == NULL)
        {
            return -1;
        }
        arr->ptr = tmp;
        arr->capacity = newcap;
    }

    char *dst = arr->ptr + arr->len;
    memcpy(dst, s, len);

    arr->len += len;

    return 0;
}

void free_dynarr(dynarr *arr)
{
    free(arr->ptr);
    arr->ptr = NULL;
    arr->capacity = 0;
    arr->len = 0;
}