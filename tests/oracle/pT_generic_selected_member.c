/* C11 6.5.1.1p4: a generic selection is an lvalue when the expression that it selects is one. The
 * member of a selected record, compound literal or call is read, and a selected pointer is followed. */
#include <stdio.h>

typedef struct { signed char tag; unsigned low : 5; int high : 3; int cells[3]; double weight; const char *name; } Row;
typedef struct { int pair[2]; } Pair;
typedef union { float real; unsigned bits; } Both;

static Row rows[2] = {{-4, 21, -3, {5, 6, 7}, 2.5, "ab"}, {9, 3, 2, {1, 2, 8}, 0.5, "cd"}};
static Both both = {1.0f};
static int calls;

static Row second(void) { calls++; return rows[1]; }

int main(void) {
    Row local = rows[0], *at = rows;
    int table[4] = {1, 2, 3, 4};
    int i = 2, zero = 0;
    printf("%d %u %d\n", _Generic(1, int: local, default: 0).tag,
           (unsigned)_Generic(1, int: local, default: 0).low, _Generic(1, int: local, default: 0).high);
    printf("%d %d %d\n", _Generic(1, int: rows[1], default: 0).cells[i], _Generic(1, int: *at, default: 0).cells[1],
           _Generic(1, unsigned: 0, default: zero ? local : rows[1]).cells[0]);
    printf("%g %s %c\n", _Generic(1, int: local, default: 0).weight, _Generic(1, int: local, default: 0).name,
           _Generic(1, int: rows[1], default: 0).name[1]);
    zero = _Generic(1, int: second(), default: 0).cells[2];
    printf("%d %d\n", zero, calls);
    printf("%d %d\n", _Generic(1, int: (Pair){{4, 5}}, default: (Pair){{6, 7}}).pair[1],
           _Generic(1u, int: (Pair){{4, 5}}, default: (Pair){{6, 7}}).pair[0]);
    printf("%d\n", _Generic(1, int: both, default: 0).bits == 0x3f800000u);
    printf("%d %d %d\n", _Generic(1, int: at, default: 0)->cells[1], _Generic(1, int: at + 1, default: 0)[0].tag,
           _Generic(1, int: table, default: 0)[i]);
    printf("%d\n", _Generic(1, int: _Generic(1u, unsigned: rows[1], default: 0), default: 0).cells[2] + 1);
    int grid[2][3] = {{1, 2, 3}, {4, 5, 6}};
    printf("%d %d %d\n", (int)(&_Generic(1, int: table)[2] - table), (int)(&_Generic(1, int: grid)[1][2] - grid[1]),
           (int)(&_Generic(1, int: rows)[1] - rows));
    printf("%d %d\n", *&_Generic(1, int: at)->cells[1], *&_Generic(1, int: table)[i]);
    ++_Generic(1, int: table)[1];
    --_Generic(1, int: at)->cells[0];
    printf("%d %d %d\n", ++_Generic(1, int: at)->cells[2], table[1], rows[0].cells[0]);
    return 0;
}
