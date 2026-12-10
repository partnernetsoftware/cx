#include <stdio.h>

struct Small { unsigned char a, b; };
static struct Small seed = {18, 52};
struct Record { int tag; double amount; };
static struct Record record = {42, -6};
static struct Record records[] = {{7, 1.25}};

static struct Small get(int adjust) {
    struct Small v = seed;
    struct Small *p = &v;
    p->a += adjust;
    return *p;
}

int main(void) {
    struct Small a = get(3);
    struct Small b = a;
    struct Small c = *(&b);
    printf("%u %u %u %u %u %u\n", a.a, a.b, b.a, b.b, c.a, c.b);
    printf("%d %.2f %d %.2f\n", record.tag, record.amount, records[0].tag, records[0].amount);
    return 0;
}
