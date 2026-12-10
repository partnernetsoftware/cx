#include <stdio.h>
typedef struct { char **s; int n; } T;
typedef struct { int *rows; long v[4]; char tag; } Tab;
static char g0[4];
static char g1[4];
static char *grows[2];
static T gt;
static T *gp;
static Tab gtabs[2];
static int gr0[3] = {10, 20, 30};
static int gr1[3] = {40, 50, 60};
static int gat[2];
int main(void) {
    g0[0] = 'a'; g0[1] = 'b'; g0[2] = 'c';
    g1[0] = 'x'; g1[1] = 'y'; g1[2] = 'z';
    gp = &gt; grows[0] = g0; grows[1] = g1; gt.s = grows; gt.n = 2;
    int i = 0, j = 1;
    gp->s[i][j] = 'Z';
    gt.s[1][0] = 'W';
    printf("%c %c %s %s\n", gp->s[0][1], gt.s[1][0], g0, g1);
    gtabs[0].rows = gr0; gtabs[1].rows = gr1;
    gtabs[1].tag = 'k'; gtabs[0].v[3] = 9;
    gat[1] = 2;
    int x = gtabs[1].rows[gat[1]++];
    printf("%d %d %c %ld\n", x, gat[1], gtabs[1].tag, gtabs[0].v[3]);
    return 0;
}
