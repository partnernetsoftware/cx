#include <stdio.h>

struct Triple { int a; int b; int c; };
struct Entry { struct Triple value; int guard; };
static struct Entry table[2];

int main(void) {
    struct Triple x;
    x.a = 53; x.b = 54; x.c = 55;
    table[0].guard = 63;
    table[1].guard = 64;
    int index = 0;
    table[index++].value = x;
    if (table[0].value.a != 53 || table[0].value.b != 54 || table[0].value.c != 55) return 1;
    if (table[0].guard != 63 || table[1].guard != 64 || index != 1) return 2;
    table[0].value = table[0].value;
    if (table[0].value.a != 53 || table[0].value.b != 54 || table[0].value.c != 55) return 3;
    printf("COPY_TAIL MATCH\n");
    return 0;
}
