// covers: C99-6.3.1.1
#include <stdio.h>

struct Flags { unsigned int u : 3; signed int s : 4; };

static void report(struct Flags *f) {
    int diff = f->u - 9;
    int shift = f->u << 5;
    printf("%d %d %d %d %d\n", diff, shift, f->s + f->u, f->u - 9 < 0, (f->u ^ 16) == 23);
}

int main(void) {
    struct Flags first = { 7u, -5 };
    struct Flags second = { 2u, -3 };
    report(&first);
    report(&second);
    return 0;
}
