// covers: C99-6.5.6 6.5.2.3
#include <stdio.h>

struct Item {
    union { struct { int key[2]; int extra; } record; int tag; } body;
};

static int probe(struct Item *p) {
    struct Item *q = p - 1;
    struct Item *next = q + 1;
    next->body.record.key[1] += q->body.record.key[0];
    return (p - 1)->body.record.extra + (q + 1)->body.record.key[1];
}

static void run(int seed) {
    struct Item values[] = {{{{ {seed, 5}, 7 }}}, [2] = {{{ {11, 13}, 17 }}}};
    struct Item *p = values + 1;
    int sum = probe(p);
    printf("%d %d %d %d %d %d\n", (int)(sizeof values / sizeof *values), sum,
           values[0].body.record.key[1], values[1].body.tag, values[2].body.record.key[1],
           (p - 1)->body.record.key[0]);
}

int main(void) {
    run(3);
    run(9);
    struct Pair { int lo, hi; };
    struct Pair flat[] = {1, 2, 3, 4};
    printf("%d %d %d\n", (int)(sizeof flat / sizeof *flat), flat[0].hi, flat[1].lo);
    return 0;
}
