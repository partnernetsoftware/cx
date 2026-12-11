#include <stdio.h>

struct Bits {
    unsigned int low : 3;
    signed int delta : 5;
    unsigned int : 0;
    unsigned int high : 7;
    unsigned char guard;
};
union Word { unsigned long long word; struct Bits bits; };

static struct Bits make(int n) {
    struct Bits b = {.delta = -7, .low = 5, .high = 91, .guard = 61};
    b.high = n;
    return b;
}
static union Word word(void) {
    union Word w = {.word = 0x102030405060708ULL};
    return w;
}
static struct Bits forward(int n) { return make(n); }
static int value(struct Bits b, struct Bits c) {
    b.low = 1;
    return b.low + b.high + b.delta + c.high;
}

int main(void) {
    struct Bits b = forward(126);
    union Word w = word();
    b = forward(88);
    b.low = 6;
    printf("%d %d %d %d %d %d %llu\n", (int)sizeof(struct Bits), (int)b.low,
           b.delta, (int)b.high, (int)b.guard, value(b, make(7)), w.word);
    printf("%d %d\n", forward(45).delta, (int)make(54).high);
    return b.low != 6;
}
