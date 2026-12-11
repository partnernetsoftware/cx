// covers: C99-6.2.4 C99-6.5.2.5 C99-6.5.15
#include <stdio.h>

struct Record { int cells[2]; };
int main(void) {
    struct Record *outer = &(struct Record){{2, 3}};
    for (int i = 0; i < 2; ++i) {
        struct Record *p = i ? outer : &(struct Record){{5, 8}};
        p->cells[1] += 10;
        printf("%d %d %d\n", p->cells[0], p->cells[1], outer->cells[1]);
    }
    printf("%d %d\n", outer->cells[0], outer->cells[1]);
    return 0;
}
