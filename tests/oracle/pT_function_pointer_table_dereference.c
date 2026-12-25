// covers: C99-6.5.3 C99-6.5.2.1 C99-6.5.3.4
#include <stdio.h>

/* `*table` is the first row of a table of function pointers, and a row or an
   element reached with `*` calls the same function as the subscript. */
typedef int (*Op)(int, int);
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static int mul(int a, int b) { return a * b; }
static const char *word(int a) { return a ? "yes" : "no"; }
static const char *digit(int a) { return a ? "one" : "zero"; }
static Op table[2][3] = {{add, sub, mul}, {mul, add, sub}};
static int (*spelled[2][3])(int, int) = {{add, sub, mul}, {mul, add, sub}};
static const char *(*words[2])(int) = {word, digit};

int main(void) {
    Op local[2][3] = {{add, sub, mul}, {mul, add, sub}};
    int rows = (int)(sizeof table / sizeof *table), total = 0;
    printf("%d %d\n", rows, (int)(sizeof *table / sizeof **table));
    printf("%d %d\n", (int)(sizeof spelled / sizeof *spelled), (int)(sizeof local / sizeof *local));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < (int)(sizeof *table / sizeof **table); j++)
            total = total * 3 + table[i][j](7, 3);
    printf("%d\n", total);
    printf("%d %d %d\n", (*table[1])(7, 3), (**table)(7, 3), (*spelled[1])(7, 3));
    printf("%d %d\n", (**local)(7, 3), (*local[1][2])(7, 3));
    printf("%d %d\n", (*spelled)[1](7, 3), (*local)[2](7, 3));
    printf("%s %s %s\n", (*words[0])(0), (*words[1])(1), (**words)(1));
    return 0;
}
