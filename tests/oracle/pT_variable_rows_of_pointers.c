/* C99 6.7.5.2: the rows of an array whose bound is a variable, with pointers as elements. */
#include <stdio.h>
static char s[] = "abcdefghijklmnopqrstuvwxyz";
static int v1(int n, char *m[][n]) { return *m[1][2]; }
static int v2(int n, char *(*m)[n]) { return *m[1][2]; }
static int v3(int n, char *m[][n]) { return (int)sizeof *m; }
static int v4(int n, char *m[][n]) { m++; return *m[0][1]; }
static int v5(int n, char *m[2][n]) { return *(*(m + 1) + 1)[0]; }
static int v6(int n, int m[][n]) { return m[1][2]; }
static int v7(int n, char *m[][n]) { return (int)((char *)(m + 1) - (char *)m); }
static int v8(int n, char *m[][n]) { return (int)((char *)&m[1] - (char *)&m[0]); }
static void v9(int n, char *m[][n]) { m[1][0] = s + 20; }
static int v10(int n, char **m[][n]) { return **m[1][1]; }
int main(void) {
    char *a[2][3]; int i, j, b[2][3] = {{1, 2, 3}, {4, 5, 6}}; char **q[2][2];
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) a[i][j] = s + i * 3 + j;
    q[1][1] = &a[1][1];
    printf("%d ", v1(3, a)); printf("%d ", v2(3, a)); printf("%d ", v3(3, a)); printf("%d ", v4(3, a)); printf("%d ", v5(3, a));
    printf("%d ", v6(3, b)); printf("%d ", v7(3, a)); printf("%d ", v8(3, a)); v9(3, a); printf("%d ", *a[1][0]); printf("%d\n", v10(2, q));
    return 0;
}
