/* Subscripts that are one local variable: each width and sign, elements of 1 to 56 bytes, rows, the end of an array. */
#include <stdio.h>
struct R { int v[3]; char c[5]; };
static struct R r[4];
static double m[6][7];
static short q[3][4][5];
static int big[300];
static long wide[4] = {1, 2, 3, 4};

static long sum(const long *p, int i, unsigned u, long l, unsigned long ul) { return p[i] + p[u] * 10 + p[l] * 100 + p[ul] * 1000; }
int main(void) {
    unsigned n = 0; long loc[4] = {1, 2, 3, 4};
    for (int i = 0; i < 6; i++) for (int j = 0; j < 7; j++) m[i][j] = i * 10 + j;
    for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) for (int k = 0; k < 5; k++) q[i][j][k] = (short)(i * 100 + j * 10 + k);
    for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) { r[i].v[j] = i + j; r[i].c[j] = (char)(i * j); }
    for (int i = 0; i < 300; i++) big[i] = i;
    double t = 0; for (int i = 5; i >= 0; i--) for (int j = 0; j < 7; j++) t = t * 1.5 + m[i][j];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 4; j++) for (int k = 0; k < 5; k++) n = n * 3u + (unsigned)q[i][j][k];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) n = n * 5u + (unsigned)(r[i].v[j] + r[i].c[j]);
    int k = -1; int *mid = &big[200]; int e = 300; int *end = &big[e];
    short sh = 2; signed char sc = -1; char *str = "hello"; int w = 1;
    { enum { w = 3 }; n += (unsigned)big[w]; }
    unsigned long ul = 3; unsigned u = 2; long l = 1;
    printf("%ld %ld\n", wide[ul] * 100 + wide[u] * 10 + wide[l], loc[ul] * 100 + loc[u] * 10 + loc[l]);
    printf("%.3f %u %d %d %ld %c %c %d\n", t, n, mid[k], (int)(end - big), sum(loc + 1, k, 1, 2, 0), str[w], "xyz"[w], mid[sh] + mid[sc]);
    int (*row)[7][2]; static int rows[3][7][2]; row = rows; int a = 2, b = 6, c = 1; row[a][b][c] = 77; big[a]++; big[b] += a; --big[c];
    printf("%d %d %d %d\n", rows[2][6][1], big[a], big[b], big[c]);
    return 0;
}
