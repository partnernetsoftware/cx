// covers: C99-6.7.8
#include <stdio.h>

struct Row { int a, b; int cells[2]; };
static struct Row rows[5] = {[2].b = 7, 8, 9, [4].cells[1] = 11};
int main(void) {
    for (int i = 0; i < 5; ++i)
        printf("%d %d %d %d\n", rows[i].a, rows[i].b, rows[i].cells[0], rows[i].cells[1]);
    return 0;
}
