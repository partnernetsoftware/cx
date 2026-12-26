// covers: C11-6.5.1.1
/* typeof of an object, and elements with qualifiers of their own: the association is the one that gcc takes. */
#include <math.h>
#include <stdio.h>

static long long wide;
static const char *text;
static int *const table[2];
static int *volatile changing[2];
static int *const *rows = table;
static const int numbers[2];
static int *const single;
static void *const any[2];

int main(void) {
    long long local = 0;
    printf("%d %d %d\n", _Generic(wide, __typeof__(wide): 1, default: 0), _Generic(text, __typeof__(text): 1, default: 0),
           _Generic(&local, __typeof__(&local): 1, default: 0));
    printf("%d\n", _Generic(sin, int (*)(double): 1, default: 0));
    printf("%d %d %d %d\n", _Generic(any[1], void *const: 1, default: 2), _Generic(table[1], int *: 1, default: 2),
           _Generic(changing[1], int *: 1, default: 2), _Generic(*rows, int *: 1, default: 2));
    printf("%d %d\n", _Generic(numbers[1], int: 1, default: 2), _Generic(single, int *: 1, default: 2));
    return 0;
}
