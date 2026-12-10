#include <stdio.h>

typedef struct { int n; int k; long v; } A;
struct Triple { int a; int b; int c; };
struct Box { struct Triple payload; int guard; };

int main(void) {
    A x = {1, 2, 3};
    A y;
    y = x;
    if (y.n != 1 || y.k != 2 || y.v != 3) return 1;
    struct Triple pair[2];
    struct Box d;
    void *raw = pair;
    pair[0].a = 41; pair[0].b = 42; pair[0].c = 43;
    pair[1].a = 51; pair[1].b = 52; pair[1].c = 53;
    d.guard = 444;
    int index = 1;
    d.payload = ((struct Triple *)raw)[index++];
    if (d.payload.a != 51 || d.payload.b != 52 || d.payload.c != 53) return 2;
    if (d.guard != 444 || index != 2) return 3;
    ((struct Triple *)raw)[--index].b = 77;
    if (pair[0].b != 42 || pair[1].b != 77 || index != 1) return 4;
    printf("EXACT MATCH\n");
    return 0;
}
