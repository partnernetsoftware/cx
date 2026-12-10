#include <stdint.h>
#include <stdio.h>

static int backward(int n) {
    int outer[n];
    outer[0] = 73;
    uintptr_t seen = 0;
    int i = 0;
    if (0) { again:; }
    int a[n + i % 2];
    a[0] = i;
    if (i == 0) seen = (uintptr_t)a;
    if (i == 2 && (uintptr_t)a != seen) return 1;
    if (++i < 10000) goto again;
    if (a[0] != 9999 || outer[0] != 73) return 2;
    return 0;
}

static int loops(int n) {
    int outer[n];
    outer[0] = 89;
    uintptr_t seen = 0;
    int i = 0;
    for (;;) {
        int a[n];
        if (i == 0) seen = (uintptr_t)a;
        if ((uintptr_t)a != seen) return 3;
        if (++i == 3) break;
        if (i == 1) continue;
    }
    i = 0;
    do {
        int a[n];
        if (i == 0) seen = (uintptr_t)a;
        if ((uintptr_t)a != seen) return 4;
        if (++i == 1) continue;
    } while (i < 3);
    i = 0;
    while (i < 3) {
        int a[n];
        if (i == 0) seen = (uintptr_t)a;
        if ((uintptr_t)a != seen) return 7;
        i++;
        switch (i) {
        case 1: {
            int inner[n];
            inner[0] = 5;
            if (inner[0] == 5) continue;
            return 8;
        }
        default: break;
        }
    }
    {
        int a[n];
        a[0] = 22;
        if (a[0] == 22) goto done;
    }
    return 5;
done:
    return outer[0] == 89 ? 0 : 6;
}

int main(void) {
    int a = backward(13), b = loops(9);
    printf("%d %d\n", a, b);
    return a || b;
}
