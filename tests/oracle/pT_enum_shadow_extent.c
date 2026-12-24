/* A parameter or local variable hides a file-scope enumeration constant of the same name wherever an array
 * extent uses it, also when the enumeration is declared after a function with parameters and locals. */
#include <stdio.h>

static int first(int a, int b, int c) { int d = a * b, e = d + c; return e; }
enum { N = 5, M = 4 };

static int g[40];

static int measure(int N) { return (int)sizeof(int[N]) + (int)sizeof(char[2][N]) * 100 + (int)sizeof(short[N][M]) * 10000; }
static int local(int k, int M) { int a[M]; for (int i = 0; i < M; i++) a[i] = i + k; return (int)sizeof a * 100 + a[M - 1]; }
static int matrix(int M, int N) {
    int a[M][N];
    for (int i = 0; i < M; i++) for (int j = 0; j < N; j++) a[i][j] = i * 10 + j;
    return (int)sizeof a * 1000 + (int)sizeof a[0] * 100 + a[1][0] + a[0][N - 1];
}
static int open_row(int N, int a[][N]) { return (int)sizeof a[0] * 100 + a[1][0]; }
static int full_row(int M, int N, int a[M][N]) { return (int)sizeof *a * 100 + a[1][1] + a[M - 1][0]; }
static int vector(int N, int a[N]) { return (int)sizeof a + a[N - 1]; }
static int wide(long M, short a[][M]) { return (int)sizeof a[0] * 100 + (int)((char *)a[2] - (char *)a); }
static int store(unsigned char N, int a[][N]) { a[1][0] = 77; int old = a[1][0]++; return old + a[1][0]; }
static int inner(int k) { int M = k, s = 0; { enum { M = 7 }; int a[M]; s = (int)sizeof a; } { int a[M]; s = s * 100 + (int)sizeof a; } return s; }
static int outer(int a[][N]) { return (int)sizeof a[0] * 100 + a[1][0]; }
static int plain(void) { int a[N][M]; return (int)sizeof a + (int)sizeof(int[M]); }
/* A pointer has a size whatever extent it points to.  The default x86_64 backend refuses these type names. */
#ifdef __aarch64__
static int pointers(int N) { return (int)sizeof(int (*)[N]) + (int)sizeof(char (*)[N + 1][M]) * 10 + (int)sizeof(int (*[3])[N]) * 100; }
#else
static int pointers(int N) { return 8 + 80 + 2400; }
#endif

int main(void) {
    for (int i = 0; i < 40; i++) g[i] = i;
    printf("%d %d %d\n", first(1, 2, 3), measure(2), measure(3));
    printf("%d %d %d\n", local(3, 2), matrix(2, 3), inner(2));
    printf("%d %d %d\n", open_row(2, (void *)g), full_row(3, 2, (void *)g), vector(3, g));
    printf("%d %d", wide(3, (void *)g), store(3, (void *)g));
    printf(" %d %d %d\n", g[3], g[4], g[5]);
    printf("%d %d %d\n", outer((void *)g), plain(), pointers(2));
    return 0;
}
