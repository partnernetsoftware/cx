#include <stdio.h>
typedef struct { long a; long b; } Pair;
typedef struct { long v[5]; } Big;
static Pair mk_pair(long x, long y) { Pair p = { x + 1, y * 2 }; return p; }
static Big mk_big(long s) { Big b = {{ s, s+1, s+2, s+3, s+4 }}; return b; }
int main(void) {
    Pair p = mk_pair(10, 21);
    Big b = mk_big(100);
    printf("%ld %ld %ld\n", p.a, p.b, b.v[0] + b.v[4]);
    return (p.a == 11 && p.b == 42 && b.v[0] + b.v[4] == 204) ? 0 : 1;
}
