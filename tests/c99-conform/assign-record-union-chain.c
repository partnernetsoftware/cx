// covers: C99-6.5.16
#include <stdio.h>

union Value { int cells[3]; double number; };
struct Record { int tag; union Value value; };
int main(void) {
    struct Record slots[3] = {{7, {{11, 22, 33}}}, {0, {{0}}}, {0, {{0}}}};
    struct Record *src = &slots[0];
    slots[2] = slots[1] = *src;
    src->value.cells[1] = 90;
    slots[1].value.cells[0] = 70;
    printf("%d %d %d %d %d %d\n", slots[2].tag, src->value.cells[1],
           slots[1].value.cells[0], slots[2].value.cells[0],
           slots[2].value.cells[1], slots[2].value.cells[2]);
    return 0;
}
