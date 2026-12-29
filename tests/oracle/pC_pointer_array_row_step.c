#include <stdio.h>
/* An array of arrays of pointers decays to a pointer to its row. */
static char *g[2][3];
static int size_of_row(char *m[][3]) { return (int)sizeof *m; }
static int step(char *m[][3]) { return (int)((char *)(m + 1) - (char *)m); }
static char s[] = "abcdefghijklmnopqrstuvwxyz";
static int variable(int n, char *m[][n]) { return *m[1][2]; }
int main(void) {
    char *a[2][3];
    int i, j;
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) a[i][j] = s + i * 3 + j;
    printf("%d %d\n", (int)sizeof *a, (int)sizeof *g);
    printf("%d %d\n", (int)((char *)(g + 1) - (char *)g), (int)((char *)(&a[0] + 1) - (char *)a));
    printf("%d %d %d\n", (int)(&a[1] - &a[0]), size_of_row(a), step(a));
    printf("%d\n", variable(3, a));
    return 0;
}
