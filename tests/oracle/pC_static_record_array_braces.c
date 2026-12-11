#include <stdio.h>
struct Entry { int a, b; };
struct Table { struct Entry row[2][2]; int guard; };
static struct Table sparse = {{[1] = {{7}, {9, 11}}}, 23};
static struct Table flat = {1, 2, 3, 4, 5, 6, 7, 8, 29};
static void show(struct Table *p) {
    printf("%d %d %d %d %d %d %d %d / %d\n", p->row[0][0].a, p->row[0][0].b,
           p->row[0][1].a, p->row[0][1].b, p->row[1][0].a, p->row[1][0].b,
           p->row[1][1].a, p->row[1][1].b, p->guard);
}
int main(void) {
    static struct Table saved = {{{{17}, {19}}}, 31};
    show(&sparse);
    show(&flat);
    show(&saved);
    return 0;
}
