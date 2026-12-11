#include <stdio.h>

static int add1(int x) { return x + 1; }
static int add10(int x) { return x + 10; }
static void ping(void) { printf("ping\n"); }

void (*fp)(void) = ping;

static int preserves_address(int condition) {
    int (*chosen)(int) = condition ? &add1 : &add10;
    return chosen == add1;
}

int main(void) {
    (fp ? ping : ping)();
    (fp ? fp : fp)();
    (fp ? fp : &ping)();
    (fp ? &ping : fp)();
    (fp ? &ping : &ping)();

    int (*f1)(int) = add1;
    int (*f2)(int) = &add10;
    printf("%d %d %d %d\n",
           (1 ? f1 : f2)(5),
           (0 ? f1 : f2)(5),
           (1 ? &add1 : &add10)(7),
           (0 ? add1 : &add10)(7));
    printf("%d %d\n", preserves_address(1), preserves_address(0));
    return 0;
}
