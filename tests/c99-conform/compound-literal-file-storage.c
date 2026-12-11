// covers: C99-6.5.2.5 C99-6.2.4
#include <stdio.h>

struct Point { int xy[2]; };
struct Page { struct Point *point; int *seq; };

static struct Page *page = &(struct Page){ &(struct Point){{2, 3}}, (int[3]){5, 7, 11} };

static int update(void) {
    page->point->xy[1] += 2;
    page->seq[2] += page->point->xy[1];
    return page->seq[2];
}

int main(void) {
    int a = update();
    int b = update();
    printf("%d %d %d\n", a, b, page->point->xy[0]);
    return 0;
}
