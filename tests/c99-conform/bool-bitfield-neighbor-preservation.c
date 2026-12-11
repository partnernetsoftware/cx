// covers: C99-6.3.1.1 C99-6.7.2.1
#include <stdio.h>

struct Flags { unsigned int low : 3; _Bool live : 1; unsigned int high : 4; };
static struct Flags flags = { 5u, 0, 11u };

static int update(struct Flags *f, double v) {
    f->live = v;
    return (int)f->low + 10 * f->live + 100 * (int)f->high;
}

int main(void) {
    int a = update(&flags, -0x1p-3);
    int b = update(&flags, -0.0);
    int c = update(&flags, 12.0);
    printf("%d %d %d %u %u\n", a, b, c, (unsigned)flags.low, (unsigned)flags.high);
    return 0;
}
