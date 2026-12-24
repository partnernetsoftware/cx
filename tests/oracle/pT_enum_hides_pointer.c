/* A block-scope enumeration constant hides a pointer, an array or a record variable of the same name. */
#include <stdio.h>

typedef struct { int a, b; } Pair;

static int pointer(int *N) { int s = *N; { enum { N = 5 }; s = s * 10 + N; } return s * 10 + N[1]; }
static int array(void) { int N[3] = {4, 5, 6}, s = N[1]; { enum { N = 8 }; int v[N]; s = s * 100 + N + (int)sizeof v; } return s * 10 + N[2]; }
static int record(Pair N) { int s = N.a; { enum { N = 7 }; s = s * 10 + N; } return s * 10 + N.b; }

int main(void) {
    int two[2] = {1, 2};
    Pair p = {3, 4};
    printf("%d %d %d\n", pointer(two), array(), record(p));
    return 0;
}
