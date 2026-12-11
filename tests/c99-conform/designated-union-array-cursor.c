// covers: C99-6.7.8
#include <stdio.h>

union Entry { int v[3]; unsigned tag; };
static union Entry entries[3] = { [0].v[1] = 11, 13, [1].tag = 17u, [2].v[0] = 19 };

int main(void) {
    printf("%d %d %d %u %d %d\n", entries[0].v[0], entries[0].v[1], entries[0].v[2],
           entries[1].tag, entries[2].v[0], entries[2].v[1]);
    return 0;
}
