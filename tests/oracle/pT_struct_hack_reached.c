/* A trailing array of one element with more memory behind the record: every way a pointer reaches it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int n; int v[1]; } H;
typedef struct { int n; H last; } L;
typedef union { int v[1]; long r[1]; } U;
typedef struct { int n; U u; } LU;
typedef struct { int n; int v[1][3]; } R;
typedef struct { H *at; } Q;

static void *room(void) { return calloc(1, 256); }
static H *same(H *p) { return p; }
static int sum(H p[], int n) { int s = 0; for (int i = 0; i < n; i++) s += p->v[i]; return s; }

int main(void) {
    H *h = room(), **hh = &h, *list[2] = {h, h};
    L *l = room(); U *u = room(); LU *lu = room(); R *r = room(); Q q = {h};
    int k = 0;
    H one = {3, {4}}, two[2] = {{1, {2}}, {3, {4}}};
    for (int i = 0; i < 12; i++) {
        h->v[i] = i; (*h).v[i] += 1; h[0].v[i] *= 3; k += (h)->v[i]; same(h)->v[i]++; (*hh)->v[i]++;
        list[1]->v[i] += 2; (*list[0]).v[i]--; q.at->v[i] ^= 5; (h + 0)->v[i]++;
        l->last.v[i] = i; k += (l->last).v[i]; (&l->last)->v[i]++;
        u->v[i] = i * i; (*u).v[i]--; lu->u.v[i] = -i; r->v[i / 3][i % 3] = 90 - i;
    }
    for (int i = 0; i < 12; i++)
        printf("%d %d %d %d %d\n", h->v[i], l->last.v[i], u->v[i], lu->u.v[i], r->v[i / 3][i % 3]);
    printf("%d\n", k);
    k = 0;
    one.v[k]++; two[1].v[k]--; two->v[k] += 5; (one).v[k]++;
    printf("%d %d %d %d %d\n", sum(h, 12), one.v[0], two[0].v[0], two[1].v[0], &one.v[1] == one.v + 1);
    return 0;
}
