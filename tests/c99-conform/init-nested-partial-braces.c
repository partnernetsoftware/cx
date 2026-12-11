// covers: C99-6.7.8
#include <stdio.h>
struct Cell { int a[2]; int code; };
struct Grid { struct Cell row[2]; int end; };
static struct Grid global = {{{{2}, 7}, {{3, 5}}}};
int main(void) {
    struct Grid local = {{{{11, 13}}, {{17}, 19}}, 23};
    printf("%d %d %d %d %d %d; %d %d %d %d %d\n",
           global.row[0].a[0], global.row[0].a[1], global.row[0].code,
           global.row[1].a[1], global.row[1].code, global.end,
           local.row[0].a[1], local.row[0].code, local.row[1].a[1], local.row[1].code, local.end);
    return 0;
}
