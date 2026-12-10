#include <stdio.h>
typedef struct { char **s; int n; } T;
typedef struct { int *rows; long v[4]; } Tab;
int main(void) {
    char a0[4] = "abc", a1[4] = "xyz";
    char *rows[2] = { a0, a1 };
    T t0; T *t = &t0; t0.s = rows; t0.n = 2;
    int i = 1, j = 2;
    t->s[i][j] = 'Q';
    char c = t->s[i][j];
    char d = t0.s[0][1];
    printf("%c %c %s %s\n", c, d, a0, a1);
    int r0[3] = {10, 20, 30}, r1[3] = {40, 50, 60};
    Tab tabs[2]; tabs[0].rows = r0; tabs[1].rows = r1;
    int at[2] = {0, 1}; int r[2];
    for (int k = 0; k < 2; k++) r[k] = tabs[k].rows[at[k]++];
    printf("%d %d %d %d\n", r[0], r[1], at[0], at[1]);
    tabs[1].v[2] = 77; tabs[0].v[at[0]++] = 5;
    printf("%ld %ld %d\n", tabs[1].v[2], tabs[0].v[1], at[0]);
    return 0;
}
