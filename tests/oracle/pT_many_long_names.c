/* 1331 functions with names of 53 characters, called directly and through a table: together the names are longer than
 * 64 KiB. */
#include <stdio.h>

#define NAME(a, b, c) one_of_many_functions_whose_names_fill_a_block_of_##a##b##c
#define ROW(M, a, b) M(a, b, 0) M(a, b, 1) M(a, b, 2) M(a, b, 3) M(a, b, 4) M(a, b, 5) M(a, b, 6) M(a, b, 7) M(a, b, 8) M(a, b, 9) M(a, b, x)
#define PAGE(M, a) ROW(M, a, 0) ROW(M, a, 1) ROW(M, a, 2) ROW(M, a, 3) ROW(M, a, 4) ROW(M, a, 5) ROW(M, a, 6) ROW(M, a, 7) ROW(M, a, 8) ROW(M, a, 9) ROW(M, a, x)
#define ALL(M) PAGE(M, 0) PAGE(M, 1) PAGE(M, 2) PAGE(M, 3) PAGE(M, 4) PAGE(M, 5) PAGE(M, 6) PAGE(M, 7) PAGE(M, 8) PAGE(M, 9) PAGE(M, x)

enum { x = 10 };
#define DEFINE(a, b, c) static int NAME(a, b, c)(int n) { return n + a * 121 + b * 11 + c; }
#define ENTRY(a, b, c) NAME(a, b, c),
#define CALL(a, b, c) sum += NAME(a, b, c)(1);

ALL(DEFINE)
static int (*table[])(int) = {ALL(ENTRY)};

static long direct(void) {
    long sum = 0;
    ALL(CALL)
    return sum;
}

int main(void) {
    int n = (int)(sizeof table / sizeof *table), wrong = 0;
    for (int i = 0; i < n; i++) wrong += table[i](5) != i + 5;
    printf("%d %d %ld\n", n, wrong, direct());
    return 0;
}
