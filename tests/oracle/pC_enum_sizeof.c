#include <stdio.h>

struct Item { const char *id; int kind; };
static const struct Item items[] = {{"a", 1}, {"b", 2}, {"c", 3}};
static unsigned short other[5];
static char grid[2][3];

enum {
    N = sizeof items / sizeof items[0],
    M = sizeof(items) / sizeof(items[0]),
    SAME_ELEM = sizeof items[0] / sizeof(struct Item),
    DISTINCT_ELEM = sizeof items / sizeof other[0],
    ROW = sizeof grid[0],
    MIX = 5 + sizeof(items) / sizeof(items[0]) * 2,
    TYPED = sizeof(unsigned short[2]) + sizeof(char *),
    FIELD = sizeof items[2].kind
};
typedef enum { WORD = sizeof(unsigned) } Word;
static char exact[M];

int main(void) {
    unsigned short local[4];
    int i = 0;
    enum { LOCAL = sizeof local / sizeof local[i++] };
    printf("%d %d %d %d %d %d %d %d %d %d %d %d %s\n", N, M, SAME_ELEM, DISTINCT_ELEM,
           ROW, MIX, TYPED, FIELD, WORD, LOCAL, i, (int)sizeof exact, items[M - 1].id);
    return 0;
}
