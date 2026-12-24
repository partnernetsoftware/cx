/* Section names of the program's own on data and functions: values, writes, zero fill and alignment. */
#include <stdio.h>

__attribute__((section(".mysec"))) int plain = 3;
int zeroed __attribute__((section(".noinit")));
static short counter __attribute__((section("counters"))) = -2;
const unsigned char table[5] __attribute__((section("tables"))) = {1, 2, 3, 200};
struct cfg { int a; const char *name; double d; } cfg __attribute__((section("cfgs"), aligned(32))) = {4, "cfg", 0.5};
int *where __attribute__((section(".data.rel"))) = &plain;
int one __attribute__((section(".data.grouped"))) = 1, two __attribute__((section(".data.grouped"))) = 2;
static const int ro __attribute__((section(".rodata.consts"))) = 11;
extern int later __attribute__((section("lates")));
int later __attribute__((section("lates"))) = 70;

__attribute__((section(".text.hot"))) static int hot(int x) { return x + 1; }
int __attribute__((section(".text.unlikely"), noinline)) cold(int x);
int cold(int x) { return x - 1; }
__attribute__((section("mycode"))) int own(int x) { return x * 3; }
__attribute__((section("mycode"))) int own2(int x) { return own(x) + 1; }

static int tick(void) {
    static int ticks __attribute__((section("tick_count"))) = 5;
    static long long total __attribute__((section("tick_total")));
    total += ++ticks;
    return (int)total;
}

int main(void) {
    int (*fp)(int) = own2;
    printf("%d %d %d %d\n", plain, zeroed, counter, *where);
    printf("%d %d %d\n", table[0], table[3], table[4]);
    printf("%d %s %.1f %d\n", cfg.a, cfg.name, cfg.d, (int)((unsigned long long)&cfg % 32));
    *where = 9; zeroed += 6; counter--; cfg.a = 8; later++;
    printf("%d %d %d %d %d\n", plain, zeroed, counter, cfg.a, later);
    printf("%d %d %d\n", one, two, ro);
    printf("%d %d %d %d\n", hot(1), cold(1), own(5), fp(5));
    tick();
    printf("%d\n", tick());
    return 0;
}
