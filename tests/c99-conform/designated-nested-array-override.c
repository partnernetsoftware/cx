// covers: C99-6.7.8
#include <stdio.h>

struct Cell { int a[3]; int tail; };
struct Grid { struct Cell rows[2]; int marker; };

static const struct Grid g = {
    .rows[0] = {{1, 2, 3}, 4}, .rows[1].a[2] = 13,
    .rows[0].a[1] = 11, .marker = 17
};

int main(void)
{
    printf("%d %d %d %d %d %d %d\n", g.rows[0].a[0], g.rows[0].a[1],
           g.rows[0].a[2], g.rows[0].tail, g.rows[1].a[1], g.rows[1].a[2], g.marker);
    return 0;
}
