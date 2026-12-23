/* A record may be initialized from any record expression, and a record declared
 * in a for header is a full object. */
#include <stdio.h>
typedef struct { int a; double b; char c[5]; } Item;
typedef struct { int n; Item work[3]; Item grid[2][2]; Item *ptr; } Work;
struct Vec { double x, y, z; };
struct Link { int v; struct Link *next; };
static Work global;
static Item make(int k) {
    Item t = { 0, 0.5, "it" };
    t.a = k;
    t.b += k;
    return t;
}
static struct Vec vec(int k) {
    struct Vec v;
    v.x = k;
    v.y = k + 1;
    v.z = k + 2;
    return v;
}
static void show(Item t) { printf("%d %.1f %s\n", t.a, t.b, t.c); }
static void copies(Work *w, int i) {
    Item first = w->work[0];
    const Item at = w->work[i];
    Item cell = w->grid[1][i], far = global.work[i], through = w->ptr[1];
    Item pick = i ? w->work[2] : w->work[0];
    show(first);
    show(at);
    show(cell);
    show(far);
    show(through);
    show(pick);
}
int main(void) {
    Work w;
    Item spare[2];
    struct Link c = { 3, 0 }, b = { 2, 0 }, a = { 1, 0 };
    long before = 11, after = 22;
    int k;
    w.n = 3;
    for (k = 0; k < 3; k++) w.work[k] = make(k + 1);
    for (k = 0; k < 4; k++) w.grid[k / 2][k % 2] = make(k + 10);
    spare[0] = make(20);
    spare[1] = make(21);
    w.ptr = spare;
    global = w;
    {
        Item local = w.work[1];
        show(local);
    }
    copies(&w, 1);
    b.next = &c;
    a.next = &b;
    for (struct Link *p = &a; p; p = p->next) printf("%d ", p->v);
    for (struct Link *p = &a, *e = &c; p != e; p = p->next) printf("%d ", p->v);
    printf("\n");
    for (struct Vec v = vec(0); v.x < 2; v.x++)
        for (struct Vec u = v; u.y < 3; u.y++) printf("%.0f%.0f%.0f ", v.x, u.y, u.z);
    printf("\n");
    for (struct Vec v = { 1, 2, 3 }, u = vec(4); v.x < u.x; v.x += 2) printf("%.0f %.0f ", v.x, u.z);
    printf("%ld %ld\n", before, after);
    return 0;
}
