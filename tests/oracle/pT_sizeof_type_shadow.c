/* The extent of an array type name in sizeof is the variable in scope, not an enumeration constant of the
 * same name it shadows, and a constant again where nothing shadows it. */
#include <stdio.h>

enum { N = 5, M = 3 };

static int param(int N) { return (int)sizeof(int[N]); }
static int wide(long long N) { return (int)sizeof(double[N]); }
static int narrow(unsigned char N) { return (int)sizeof(short[N]); }
static int local(int k) { int N = k + 1; return (int)sizeof(int[N]); }
static int block(int k) {
    int s = (int)sizeof(int[N]);
    { int N = k; s = s * 100 + (int)sizeof(int[N]); }
    return s * 100 + (int)sizeof(int[N]);
}
static int loop(void) { int s = 0; for (int N = 1; N < 4; N++) s = s * 100 + (int)sizeof(char[N]); return s; }
static int expr(int N) { return (int)sizeof(int[N + 1]) * 1000 + (int)sizeof(int[M * N]); }
static int two(int N) { return (int)sizeof(int[N][M]) * 1000 + (int)sizeof(int[M][N]); }
static int both(int N, int M) { return (int)sizeof(char[N][M]); }
static int inner(int k) { enum { N = 7 }; return (int)sizeof(int[N]) + k; }
static int pointer(int N) { return (int)sizeof(int *[N]); }
static int array(int N) { int a[N]; a[0] = 1; return (int)sizeof a + (int)sizeof(int[N]) * a[0]; }

int main(void) {
    printf("%d %d %d %d\n", param(2), wide(3), narrow(9), local(6));
    printf("%d %d %d\n", block(2), loop(), expr(2));
    printf("%d %d %d\n", two(2), both(2, 4), inner(1));
    printf("%d %d\n", pointer(2), array(4));
    printf("%d %d\n", (int)sizeof(int[N]), (int)sizeof(int[N][M]));
    return 0;
}
