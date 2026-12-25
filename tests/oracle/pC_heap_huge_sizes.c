// covers: C99-7.20
/* malloc and calloc of a size no block can have: a null pointer and ENOMEM. */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
static const size_t huge[] = {SIZE_MAX, SIZE_MAX - 1, SIZE_MAX - 15, SIZE_MAX - 16, SIZE_MAX - 20, SIZE_MAX - 4096, SIZE_MAX / 2 + 1,
    SIZE_MAX / 2 + 5, SIZE_MAX / 2, SIZE_MAX / 4, (size_t)-131072, (size_t)3 << 62};
int main(void) {
    int n = (int)(sizeof huge / sizeof *huge);
    for (int i = 0; i < n; i++) {
        volatile size_t h = huge[i];
        errno = 0; void *m = malloc(h); printf("%d: malloc %d %d", i, m != 0, errno == ENOMEM);
        errno = 0; m = calloc(h, 1); printf(" calloc %d %d", m != 0, errno == ENOMEM);
        errno = 0; m = calloc(3, h); printf(" %d %d", m != 0, errno == ENOMEM);
        errno = 0; m = realloc(0, h); printf(" realloc %d %d", m != 0, errno == ENOMEM);
        printf("\n");
    }
    volatile size_t many = SIZE_MAX / 8 + 2;
    errno = 0; void *w = calloc(many, 8); int e = errno; printf("%d %d\n", w != 0, e == ENOMEM);
    char *z = calloc(5, 40); int nz = 0; for (int i = 0; i < 200; i++) nz += z[i] != 0; printf("%d\n", nz);
    return 0;
}
