// covers: C99-6.7.8
#include <stdio.h>

union Payload { int marker; int data[2][3]; };
struct Row { union Payload slots[2]; int tail; };

int main(void) {
    struct Row r = { .slots[0].marker = 1, .slots[1].data[0][2] = 7,
                     9, 11, .tail = 13 };
    printf("%d %d %d %d %d %d %d\n", r.slots[0].marker, r.slots[1].data[0][0],
           r.slots[1].data[0][2], r.slots[1].data[1][0], r.slots[1].data[1][1],
           r.slots[1].data[1][2], r.tail);
    return 0;
}
