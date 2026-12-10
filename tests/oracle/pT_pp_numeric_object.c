#include <stdio.h>

#define BASE 0x1e
#define COUNT BASE+1
#define ONE 1
#define JOIN(a, b) a##b
#define WORD(a) #a

static int items[COUNT];
static int before(void) { return COUNT; }

#undef BASE
#define BASE 0x2e

static int after(void) { return COUNT; }

int main(void) {
    int n = JOIN(4, 2);
    printf("%zu %d %d %d %s\n", sizeof items / sizeof items[0], before(), after(), ONE+n,
           WORD(BASE+1));
    return 0;
}
