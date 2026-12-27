#include <stdio.h>
/* Rows of pointers through *, +, ++, &, parameters, members and calls. */
typedef struct T { int v; } T;
typedef char *CP;
struct S { char *x[2][3]; int *y[2][3][4]; double *d[2][2]; T *t[2][3]; CP c[2][3]; };
static char s[] = "abcdefghijklmnopqrstuvwxyz";
static int vi[24];
static T ts[6];
static double dv[4] = { 1.5, 2.5, 3.5, 4.5 };
static struct S g;
static char *ga[2][3];
static struct S f(void) { return g; }
static int walk(char *m[][3], int n) { int k = 0; for (; n--; m++) k = k * 3 + *(*m)[1]; return k; }
static int last(char *(*m)[3]) { return **(*(m + 1) + 2); }
static int deep(char *m[][3][4]) { return *m[1][2][3] + **(*(*(m + 1) + 2) + 1); }
static int rec(T *m[][3]) { return (*(m + 1))[1]->v; }
static int var(int n, char *m[][n]) { m++; return *(*m)[2] + *m[-1][1]; }
static int put(char *m[][3]) { char **r = m[1]; m[0][0] = r[2]; *(*m + 1) = r[1]; (*m)[2]++; return *m[0][0]; }
int main(void) {
    char *a[2][3], *a3[2][3][4], **aa[2][3];
    struct S l, *p = &l;
    int i, j, k, one = 1;
    for (i = 0; i < 24; i++) vi[i] = i;
    for (i = 0; i < 2; i++) for (j = 0; j < 3; j++) {
        a[i][j] = ga[i][j] = g.x[i][j] = g.c[i][j] = s + i * 3 + j;
        aa[i][j] = &a[i][j];
        ts[i * 3 + j].v = i * 3 + j;
        g.t[i][j] = &ts[i * 3 + j];
        if (j < 2) g.d[i][j] = dv + i * 2 + j;
        for (k = 0; k < 4; k++) { g.y[i][j][k] = vi + i * 12 + j * 4 + k; a3[i][j][k] = s + i * 12 + j * 4 + k; }
    }
    l = g;
    printf("%s %s %s\n", *(*(a + 1) + 2), *(*(ga + one) + one), (*(a + 1))[2]);
    printf("%s %s %s\n", *(*(l.x + 1) + 2), *(*(p->x + 1) + 1), *(*(l.c + 1) + 2));
    printf("%d %d %d\n", **(*(l.y[1] + 2) + 3), ***(*(p->y + 1) + 2), **(*(*(l.y + 1) + 1) + 1));
    printf("%.1f %d %s\n", **(*(l.d + 1) + 1), (*(*(l.t + 1) + 2))->v, **(*(aa + 1) + 2));
    printf("%s %s %d\n", *(*(f().x + 1) + 2), *(*((l = g).x + 1) + 1), **(*(*(f().y + 1) + 2) + 2));
    printf("%d %d %d\n", (int)sizeof *l.x, (int)sizeof *p->y, (int)sizeof *f().y);
    printf("%d %d %d\n", (int)sizeof &a, (int)sizeof *&a, (int)sizeof **&a);
    printf("%d %d %d\n", walk(a, 2), last(a), deep(a3));
    printf("%d %d\n", rec(l.t), var(3, a));
    printf("%s %s\n", (*&a)[1][2], (&a[0])[1][2]);
    for (k = 0, i = 0; i < 2; i++) for (j = 0; j < 3; j++) k = k * 7 + **(*(a + i) + j) - 'a';
    printf("%d %d %d\n", k, a[0] == *a, &a[1] == a + 1);
    *(*(l.x + 1) + 2) = s + 9; (*(l.x + 1))[1] = s + 8; ++*(*(p->x + 1) + 0); **p->x += 5;
    printf("%s %s %s %s %s\n", l.x[1][2], l.x[1][1], l.x[1][0], l.x[0][0], l.x[0][1]);
    i = put(a);
    printf("%d %s %s %s\n", i, a[0][0], a[0][1], a[0][2]);
    return 0;
}
