#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int is_all_zero(const unsigned char *p, size_t n) {
    for (size_t i = 0; i < n; i++) {
        if (p[i] != 0) return 0;
    }
    return 1;
}

int main(void) {
    /* 1. Same-size reuse across small, medium, and large blocks */
    size_t sizes[] = {1, 7, 8, 15, 16, 33, 64, 255, 1024, 4096, 65536, 262144};
    size_t nsizes = sizeof(sizes) / sizeof(sizes[0]);
    for (size_t i = 0; i < nsizes; i++) {
        size_t sz = sizes[i];
        unsigned char *a = (unsigned char *)malloc(sz);
        if (!a) return 1;
        memset(a, 0xA5, sz);
        free(a);

        unsigned char *b = (unsigned char *)calloc(1, sz);
        if (!b) return 2;
        int ok = is_all_zero(b, sz);
        memset(b, 0x5A, sz);
        free(b);
        printf("same_%zu:%d\n", sz, ok);
    }

    /* 2. Different-size reuse (split/coalesce/bucket reuse) */
    for (size_t i = 0; i + 1 < nsizes; i++) {
        size_t s1 = sizes[i + 1], s2 = sizes[i];
        unsigned char *a = (unsigned char *)malloc(s1);
        if (!a) return 3;
        memset(a, 0xCC, s1);
        free(a);

        unsigned char *b = (unsigned char *)calloc(s2, 1);
        if (!b) return 4;
        int ok = is_all_zero(b, s2);
        free(b);
        printf("diff_%zu_%zu:%d\n", s1, s2, ok);
    }

    /* 3. Zero sizes */
    void *z0 = calloc(0, 16);
    void *z1 = calloc(16, 0);
    void *z2 = calloc(0, 0);
    free(z0);
    free(z1);
    free(z2);
    printf("zero:ok\n");

    /* 4. Multiplication overflow must return NULL (including wrap to 0 and small non-zero low 64 bits) */
    void *ov1 = calloc((size_t)-1, 2);
    void *ov2 = calloc((size_t)1 << 33, (size_t)1 << 33);
    void *ov3 = calloc(((size_t)1 << 62) + 1, 4);
    printf("ovf:%d:%d:%d\n", ov1 == 0, ov2 == 0, ov3 == 0);
    return 0;
}
