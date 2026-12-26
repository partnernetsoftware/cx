/* C99 6.3.2.3p3, 6.5.15p6: whether an arm is a null pointer constant depends on the order of the operators in it. */
#include <stdio.h>

#define KIND(e) _Generic(e, int *: 1, void *: 2, default: 3)
#define BOTH(p, n) KIND(one ? (p) : (void *)(n)), KIND(one ? (void *)(n) : (p))

static int one = 1, zero;

int main(void) {
    int values[3] = {300, 400, 500}, *p = values;
    /* one is the value from left to right, the other the right one */
    printf("%d %d %d %d\n", BOTH(p, 1 || 0 && 0), BOTH(p, 3 == 3 && 5 == 5));
    printf("%d %d %d %d\n", BOTH(p, 1 | 2 == 2), BOTH(p, 0 == 1 || 5 == 5));
    printf("%d %d %d %d\n", BOTH(p, 1 && 2 == 1), BOTH(p, 0 == 1 < 2));
    printf("%d %d %d %d\n", BOTH(p, 6 & 4 == 4), BOTH(p, 2 == 1 && 0 == 0));
    printf("%d %d\n", KIND(one ? p : 1 && 2 == 1), KIND(zero ? 0 == 1 < 2 : p));
    printf("%d %d %d\n", *(one ? p : (void *)(1 && 2 == 1)), (one ? p : (void *)(0 == 1 < 2))[1],
           *(zero ? (void *)(2 == 1 && 0 == 0) : p + 2));
    printf("%d %d\n", (int)sizeof *(one ? p : (void *)(1 && 2 == 1)), (int)sizeof *(one ? (void *)(6 & 4 == 4) : p));
    *(one ? p : (void *)(1 && 2 == 1)) = 70000;
    *(zero ? (void *)(0 == 1 < 2) : p + 1) = -70000;
    *(one ? p + 2 : (void *)(2 == 1 && 0 == 0)) += 100000;
    printf("%d %d %d\n", values[0], values[1], values[2]);
    printf("%d %d\n", *(int *)(one ? p : (void *)(1 || 0 && 0)), *(int *)(zero ? (void *)(3 == 3 && 5 == 5) : p + 1));
    return 0;
}
