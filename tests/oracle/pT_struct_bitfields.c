#include <stdio.h>

struct Fields {
    unsigned char prefix;
    unsigned a : 9, : 3;
    signed int b : 11;
    unsigned : 0;
    unsigned short c : 13;
    unsigned char suffix;
};
static struct Fields glob = {17, 321, -401, 5555, 23};
struct Wide {
    unsigned long lo : 7;
    unsigned long hi : 57;
};
struct Tiny { unsigned x : 3; unsigned y : 5; };
struct Full { unsigned n : 32; };
struct Wrapper { int left; struct Fields f; int right; };

static int read_signed(struct Fields *p) { return p->b; }

int main(void) {
    struct Fields local = {7, 511};
    struct Wrapper nest;
    struct Wide wide = {93, 72057594037927953UL};
    struct Tiny tiny = {3};
    printf("%zu %zu %u %u\n", sizeof(struct Tiny), sizeof tiny, tiny.x, tiny.y);
    struct Fields *p = &glob;
    printf("%zu %zu %zu %zu\n", sizeof(struct Fields), sizeof glob, sizeof local, sizeof nest.f);
    printf("%d %u %d %u %d\n", p->prefix, p->a, read_signed(p), p->c, p->suffix);
    struct Full full = {2147483651U};
    int divisor = -2;
    full.n /= divisor;
    printf("%u\n", full.n);
    printf("%d %u %d %u %d\n", local.prefix, local.a, local.b, local.c, local.suffix);
    p->a += 7;
    p->b *= 2;
    unsigned old = local.a++;
    int new_b = ++p->b;
    unsigned over = 16393;
    p->c = over;
    printf("%u %d %u %u %u %d\n", p->a, new_b, p->c, old, local.a, p->suffix);
    nest.left = 17;
    nest.f.a = 255;
    nest.f.b = -7;
    nest.right = 16;
    printf("%d %u %d %d\n", nest.left, nest.f.a, nest.f.b, nest.right);
    wide.hi += 9UL;
    printf("%zu %lu %lu\n", sizeof(struct Wide), (unsigned long)wide.lo, (unsigned long)wide.hi);
    return 0;
}
