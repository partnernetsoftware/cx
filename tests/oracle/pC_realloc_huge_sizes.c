// covers: C99-7.20
/* realloc to a size no block can have: a null pointer and ENOMEM, and the block keeps its bytes and its size. */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
static const size_t huge[] = {SIZE_MAX, SIZE_MAX - 1, SIZE_MAX - 15, SIZE_MAX - 16, SIZE_MAX - 20, SIZE_MAX - 4096, SIZE_MAX / 2 + 1,
    SIZE_MAX / 2 + 5, SIZE_MAX / 2, SIZE_MAX / 4, (size_t)-131072, (size_t)3 << 62};
static int same(const char *p, size_t n, int seed) { for (size_t i = 0; i < n; i++) if (p[i] != (char)(i * 7 + seed)) return 0; return 1; }
static void fill(char *p, size_t n, int seed) { for (size_t i = 0; i < n; i++) p[i] = (char)(i * 7 + seed); }
/* The realloc of macOS returns a block of 3 MB for SIZE_MAX / 2 + 1 bytes.  The compiler that gives the expected output
 * there does not call it for such sizes; cx, which has its own heap, does. */
static char *resize(char *p, size_t n, int which) {
#if defined(__APPLE__) && !defined(__cx__)
    if (which > 5) { errno = ENOMEM; return 0; }
#endif
    (void)which;
    return realloc(p, n);
}
int main(void) {
    static const size_t have[] = {1, 100, 70000, 131072, 200000, 3000000};
    for (int i = 0; i < (int)(sizeof huge / sizeof *huge); i++) {
        volatile size_t h = huge[i];
        printf("%d:", i);
        for (int k = 0; k < 6; k++) {
            char *p = malloc(have[k]);
            fill(p, have[k], i + k);
            errno = 0; char *q = resize(p, h, i); int e = errno;
            if (q) { printf(" size %d: not a null pointer\n", k); return 1; } /* p is no block any more */
            printf(" %d%d", e == ENOMEM, same(p, have[k], i + k));
            char *other = malloc(have[k]);
            fill(other, have[k], 99);
            p = realloc(p, have[k] + 40);
            printf("%d", same(p, have[k], i + k));
            free(p); free(other);
        }
        printf("\n");
    }
    return 0;
}
