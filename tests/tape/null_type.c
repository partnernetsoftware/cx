/* The type of the macro NULL, and streams and functions as operands that are not evaluated. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
static int two(int a) { return a * 2; }
typedef int fn(int);
int64_t main(void) {
    int i = 3, *p = &i, zero = 0;
    printf("%d %d %d\n", (int)sizeof NULL, (int)sizeof(zero ? NULL : NULL), (int)sizeof(zero ? 0 : NULL));
    printf("%d\n", _Generic(NULL, void *: 1, int: 2, default: 3));
    printf("%d %d %d\n", _Generic(zero ? NULL : p, void *: 1, int *: 2, default: 3),
           _Generic(zero ? p : NULL, void *: 1, int *: 2, default: 3),
           _Generic(zero ? (NULL) : p, void *: 1, int *: 2, default: 3));
    printf("%d %d\n", (int)sizeof(*(zero ? NULL : p)), *(zero ? NULL : p) + 1);
    __typeof__(NULL) v = p;
    printf("%d %d %d\n", (int)sizeof v, v == p, (int)sizeof(__typeof__(*NULL)));
    printf("%d %d %d\n", _Generic(stdout, FILE *: 1, default: 0), _Generic(stderr, void *: 2, FILE *: 1, default: 0),
           (int)sizeof stdin);
    __typeof__(stdout) out = stdout;
    fputs("out\n", out);
    printf("%d %d %d %d\n", (int)sizeof(two), (int)sizeof(fn), (int)sizeof(*two), (int)sizeof(__typeof__(two)));
    return two(0);
}
