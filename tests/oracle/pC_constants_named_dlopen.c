/* Enumeration constants and a tag of the program that are named like functions of the dynamic loader. */
#include <stdio.h>
enum code { first = 3, dlopen, last = dlopen + 5 };
static int sum(int at, int n) {
    enum { none, dlsym = 7, many };
    return at * dlsym + many + n;
}
static int empty(const void *p) {
    const struct dlsym *q = p;
    return q == 0;
}
int main(void) {
    enum code c = dlopen;
    int table[dlopen] = {dlopen, last};
    printf("%d %d %d %d\n", sum(dlopen, last), c == dlopen, table[0] + table[1], empty(0) + empty(table));
    switch (table[0]) {
    case dlopen: printf("four\n"); break;
    default: printf("other\n");
    }
    return 0;
}
