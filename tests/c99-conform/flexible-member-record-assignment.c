// covers: C99-6.7.2.1 C99-6.5.16.1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Record { unsigned long len; unsigned long item[]; };

int main(void) {
    struct Record *src = malloc(sizeof *src + 2 * sizeof src->item[0]);
    struct Record *dst = malloc(sizeof *dst + 2 * sizeof dst->item[0]);
    if (!src || !dst) { free(src); free(dst); return 2; }
    src->len = 2;
    src->item[1] = 19;
    dst->len = 0;
    dst->item[1] = 41;
    *dst = *src;
    printf("%zu %zu %lu %lu\n", sizeof *dst, offsetof(struct Record, item),
           dst->len, dst->item[1]);
    free(src);
    free(dst);
    return 0;
}
