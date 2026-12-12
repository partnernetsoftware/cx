#include <stdio.h>

struct Cell { signed char a; short b; unsigned int c; };
union Overlay { unsigned long wide; unsigned char byte; };
struct Wrap { struct Cell cell; union Overlay value; long guard; short row[3]; };

static long change(struct Wrap *p) {
    p->cell.a = -7;
    p->cell.b = -321;
    p->value.byte = 171;
    return p->cell.a + p->cell.b;
}

static int by_value(long tag, int extra, struct Wrap copy) {
    copy.cell.c = 5;
    copy.row[0] = 123;
    return (int)tag + extra + copy.cell.c + copy.row[0] + copy.row[2];
}

int main(void) {
    struct Wrap x = {{1, 23, 44}, {0x102030405060708UL}, 9, {6, 1}};
    struct Wrap y = {{-1}, {.byte = 255}, 2, {1}};
    long changed = change(&x);
    y = x;
    y.cell.b = 111;
    printf("%d %d %d %ld %d %d %ld %ld\n", (int)sizeof(struct Cell),
           (int)sizeof(union Overlay), (int)sizeof(struct Wrap), changed,
           x.cell.b, y.cell.b, (long)(x.value.wide & 255), y.guard);
    printf("%d %d %d\n", by_value(7, 4, y), y.row[0], y.cell.c);
    return x.cell.c != 44 || y.cell.c != 44 || y.row[0] != 6 ||
           x.value.wide != y.value.wide;
}
