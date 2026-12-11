// covers: C99-6.7.8
#include <stdio.h>

struct Row { int a, b; int cells[2]; };
int main(void) {
    int n = 6;
    struct Row rows[4] = {{n}, {.b = 5, .cells = {4}}, {2, 3}};
    for (int i = 0; i < 4; ++i)
        printf("%d %d %d %d\n", rows[i].a, rows[i].b, rows[i].cells[0], rows[i].cells[1]);
    return 0;
}
