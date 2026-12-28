#include <stdio.h>

struct R { unsigned a:3, b:6; short n; float f; char name[8]; };
static struct R rows[] = {{5, 53, -17, 1.25f, "one"}, {6, 35, 42, -2.5f, "two"}};
static char bytes[] = "ab\0cd";
static unsigned long long words[] = {0x123456789abcdef0ULL, 7};
static int grid[2][4] = {{11, 13}, [1][2] = -9};
static int *p = &grid[1][2];
static unsigned char sparse[1000000] = {[999999] = 71};
static int counter = -13;
static int tick(void) {
    static struct { double step; char tag[4]; } state = {1.5, "ok"};
    state.step += 0.5;
    return state.tag[1] == 'k' ? (int)(state.step * 2) : -1;
}
int main(void) {
    int t = tick();
    rows[0].a++;
    rows[1].name[0] = 'T';
    bytes[2] = ':';
    *p += grid[0][1];
    words[0] += words[1];
    counter += tick();
    printf("%u %u %d %d %s %s %d %d %d %d %d %d\n", (unsigned)rows[0].a,
           (unsigned)rows[0].b, rows[0].n, (int)(rows[1].f * 2), rows[1].name,
           bytes, grid[1][2], grid[0][3], words[0] == 0x123456789abcdef7ULL,
           sparse[999999], t, counter);
    return 0;
}
