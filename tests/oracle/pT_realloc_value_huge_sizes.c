/* realloc called by name and through its value, for sizes over PTRDIFF_MAX: a null pointer and ENOMEM, and the block keeps its bytes. */
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef void *Resize(void *, size_t);

/* pC_realloc_huge_sizes.c says why the reference for macOS does not call its library. */
#if defined(__APPLE__) && !defined(__cx__)
static void *resize(void *p, size_t n) {
    if (n <= PTRDIFF_MAX) return realloc(p, n);
    errno = ENOMEM;
    return 0;
}
#else
#define resize realloc
#endif

static struct { int n; Resize *f; } table[1];

static Resize *choose(void) { return resize; }

static int direct(size_t n) {
    char *p = malloc(100);
    p[99] = 71;
    errno = 0;
    char *q = resize(p, n);
    int e = errno;
    if (q) return -2;
    int kept = p[99] == 71;
    free(p);
    return kept * 10 + (e == ENOMEM);
}

static int check(Resize *f, size_t have, size_t n) {
    unsigned char *p = malloc(have);
    if (!p) return -1;
    p[0] = 17; p[have - 1] = 71;
    errno = 0;
    void *q = f(p, n);
    int e = errno;
    if (q) return -2; /* P is no block any more */
    int kept = p[0] == 17 && p[have - 1] == 71;
    p = f(p, have + 100);
    if (!p) return -3;
    kept += p[0] == 17 && p[have - 1] == 71;
    free(p);
    return kept * 10 + (e == ENOMEM);
}

int main(void) {
    static const size_t sizes[] = {(size_t)PTRDIFF_MAX + 1, (size_t)PTRDIFF_MAX + 5, SIZE_MAX - 131071, SIZE_MAX};
    table[0].f = resize;
    for (int i = 0; i < 4; i++) {
        Resize *volatile local = resize;
        printf("%d: %d %d %d %d\n", i, check(local, 100, sizes[i]), check(table[0].f, 70000, sizes[i]), direct(sizes[i]),
               check(choose(), 200000, sizes[i]));
    }
    return 0;
}
