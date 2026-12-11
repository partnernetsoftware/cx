// covers: C99-6.7.8 C99-6.5.2.3
#include <stdio.h>

union Store { long integer; double fraction; };
static int visit(int select, int delta) {
    static union Store s = { .fraction = -0x1.4p+1 };
    if (select) {
        s.integer = delta;
        return 0;
    }
    return (int)(s.fraction * 4.0);
}

static long stored_integer(int select) {
    static union Store s = { .integer = -29 };
    if (select) s.integer += 4;
    return s.integer;
}

int main(void) {
    int a = visit(0, 0);
    int b = visit(0, 9);
    int c = visit(1, 18);
    long d = stored_integer(1);
    long e = stored_integer(0);
    printf("%d %d %d %ld %ld\n", a, b, c, d, e);
    return 0;
}
