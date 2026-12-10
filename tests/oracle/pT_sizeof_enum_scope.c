#include <stdio.h>

enum { in = 1 };
struct Tag { long value; };

static int check(void) {
    int sum = 0;
    if (sizeof(enum { in = 2 })) sum += in;
    sum += in;
    switch (sizeof(enum { in = 3 })) { default: sum += in; }
    sum += in;
    while (sizeof(enum { in = 4 })) { sum += in; break; }
    do { sum += in; } while (0 * sizeof(enum { in = 70 }));
    for (sizeof(enum { in = 5 });;) { sum += in; break; }
    for (;; sizeof(enum { in = 6 })) { sum += in; break; }
    for (; sizeof(enum { in = 7 });) { sum += in; break; }
    {
        enum { bytes = sizeof(enum { in = 8 }), twice = in * 2 };
        struct Tag { char small; };
        sum += bytes + twice + sizeof(struct Tag);
    }
    return sum + in + sizeof(struct Tag);
}

int main(void) {
    printf("%d %d %zu\n", check(), in, sizeof(struct Tag));
    return 0;
}
