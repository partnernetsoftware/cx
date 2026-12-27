/* A case or default label may stand in any statement of the switch, and the statement behind it is part of it. */
#include <stdio.h>
#include <stdlib.h>
enum kind { FIRST, SECOND, THIRD };
static int bodies(int x) {
    int r = 0;
    switch (x) {
        if (0) case 1: r = 7;
        else case 2: r = 8;
        break;
        while (r < 3) case 3: r += 2;
        break;
        for (; r < 5; r++) case 4: r += 1;
        break;
        do case 5: r += 3; while (r < 7);
        break;
        if (1) default: r = 99;
    }
    return r;
}
static int last(int x) {
    int r = 1;
    switch (x) {
        if (1) default: r = 99;
    }
    return r;
}
static int copied(int n) {
    int r = 0, rounds = (n + 3) / 4;
    switch (n % 4) {
    case 0: do { r++;
    case 3:      r++;
    case 2:      r++;
    case 1:      r++;
            } while (--rounds > 0);
    }
    return r;
}
static int nested(int x, int y) {
    int r = 0;
    switch (x) {
    case 1:
        switch (y) {
            if (0) case 1: r = 1;
            if (0) default: r = 2;
            if (r) case 5: r += 50;
        }
        break;
        if (0) case 2: r = 3;
    default: r += 4;
    }
    return r;
}
static int loops(int x) {
    int r = 0;
    for (int i = 0; i < 4; i++)
        switch (x) {
        case 1: if (i == 2) case 2: continue;
            r++;
            break;
            { { case 3: r += 10; } case 4: r += 100; }
        }
    return r;
}
static int named(enum kind k) {
    int r = 0;
    switch (k) {
        if (0) case FIRST: r = 1;
        if (0) case SECOND: r = 2;
        if (0) case THIRD: r = 3;
    }
    return r;
}
static int wide(long long x) {
    int r = 0;
    switch (x) {
        while (r < 9) case 1LL << 40: case 5: again: r += 4;
    }
    if (r == 12) { r = 20; goto again; }
    return r;
}
static int release(int x) {
    int *p = malloc(sizeof *p), r = 0;
    if (!p) exit(1);
    *p = 5;
    switch (x) {
    case 1:
        if (x > 5) { free(p); return 0;
    case 2: r = *p; }
        r += *p;
    }
    free(p);
    return r;
}
int main(void) {
    for (int i = 0; i < 8; i++) printf("%d %d %d %d %d\n", bodies(i), last(i), copied(i + 1), loops(i), nested(i, 0));
    for (int i = 0; i < 7; i++) printf("%d ", nested(1, i));
    printf("\n%d %d %d\n", named(FIRST), named(SECOND), named(THIRD));
    printf("%d %d %d\n", wide(1LL << 40), wide(5), wide(0));
    printf("%d %d %d\n", release(1), release(2), release(3));
    return 0;
}
