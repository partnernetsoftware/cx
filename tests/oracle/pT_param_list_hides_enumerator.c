// covers: C99-6.2.1
/* An enumerator that a parameter list declares ends with the function; the constant of the file is seen again. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wvisibility"
#endif
enum { N = 1, M = 2 };
int declared(enum E { N = 5 } a);
static int defined(enum F { M = 7 } a) { return a + M; }
static int count[N];
int main(void) {
    printf("%d %d %d %d\n", N, M, defined(1), (int)(sizeof count / sizeof *count));
    return 0;
}
