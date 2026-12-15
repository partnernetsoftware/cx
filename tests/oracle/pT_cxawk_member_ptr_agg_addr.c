#include <stdio.h>

typedef struct { long long a; long long b; } St;
typedef struct { int x; } En;
typedef struct { St *queue; En *table; int cap; } Run;
typedef struct { const char *p; long n; } Span;
typedef struct { int x; int m; } Node;

static Node g_node = {11, 22};
static Node *get_n(int k) { g_node.x = k; return &g_node; }
static Node *get_ch(int c) { g_node.m = c; return &g_node; }
static Node *get_str(const char *s) { g_node.m = (int)(unsigned char)s[0]; return &g_node; }

int main(void) {
    /* 1. Member struct-pointer arithmetic */
    static St work[4];
    Run run;
    int state_cap = 2;
    run.queue = work;
    run.table = (En *)(run.queue + state_cap);
    run.cap = state_cap;
    long d1 = (char *)run.table - (char *)work;
    St *back = (run.queue + 3) - 1;
    long d2 = (char *)back - (char *)work;

    /* 2. Aggregate init mixing struct variable copy and braced elements */
    Span one = {"a", 1};
    Span two[3] = {one, {"[", 2}, one};

    /* 3. Address-of &(*pp)->x, &f(x)->m, &f(')')->m, &f(")")->m */
    Node *p = &g_node;
    Node **pp = &p;
    int *px = &(*pp)->x;
    int *pm1 = &get_n(42)->m;
    int v1 = *px + *pm1;
    int *pm2 = &get_ch(')')->m;
    int v2 = *pm2;
    int *pm3 = &get_str(")")->m;
    int v3 = *pm3;

    printf("%ld %ld %c %ld %c %ld %d %d %d\n",
           d1, d2, two[0].p[0], two[1].n, two[2].p[0], two[2].n, v1, v2, v3);
    return 0;
}
