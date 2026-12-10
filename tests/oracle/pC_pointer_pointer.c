#include <stdio.h>

struct Item { int n; long payload; };

static int walk(char **pp) {
    int first = **pp;
    char *old = (*pp)++;
    if (*old != first || (*pp)[0] != 'b') return 0;
    return first + (*pp)[1];
}

static int change(int **pp) {
    int before = **pp;
    **pp = before + 7;
    (*pp)[1] += 11;
    return **pp + (*pp)[1];
}

static long member(struct Item **pp) {
    (**pp).n = 8;
    (*pp)->payload += 3;
    return (*pp)[0].n + (**pp).payload;
}

int main(void) {
    char *s = "abc";
    int a[2] = {5, 13};
    int *p = a;
    struct Item item = {1, 20};
    struct Item *q = &item;
    if (walk(&s) != 196 || *s != 'b') return 1;
    if (change(&p) != 36 || a[0] != 12 || a[1] != 24) return 2;
    if (member(&q) != 31 || item.n != 8 || item.payload != 23) return 3;
    puts("POINTER_POINTER MATCH");
    return 0;
}
