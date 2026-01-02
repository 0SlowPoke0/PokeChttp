#include "vector.h"
#include <stdlib.h>
#include <string.h>

int dynarr_init(dynarr *arr, size_t initial_cap)
{
    arr->len = 0;
    arr->capacity = initial_cap;
    arr->ptr = malloc(initial_cap);
    return arr->ptr ? 0 : -1;
}

int dyn_push(dynarr *arr, const char *s, size_t len)
{
    size_t needed = arr->len + len;

    if (needed > arr->capacity)
    {
        size_t newcap = arr->capacity * 2;
        while (newcap < needed)
            newcap *= 2;

        char *tmp = realloc(arr->ptr, newcap);
        if (!tmp)
            return -1;

        arr->ptr = tmp;
        arr->capacity = newcap;
    }

    memcpy(arr->ptr + arr->len, s, len);
    arr->len += len;
    return 0;
}

void free_dynarr(dynarr *arr)
{
    free(arr->ptr);
    arr->ptr = NULL;
    arr->len = arr->capacity = 0;
}
