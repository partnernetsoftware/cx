#include <stdio.h>

typedef unsigned short uint16_t;
#define NO_INLINE __attribute__((__noinline__))
typedef struct __attribute__((packed)) First { char tag; uint16_t value; } First;
typedef struct Last { char tag; uint16_t value; } __attribute__((__packed__)) Last;
struct Direct { char tag; uint16_t value; } __attribute__((packed));

static int NO_INLINE next(int n) { return n + 1; }

int main(void) {
    Last a;
    a.value = 1234;
    goto done;
    return 1;
done: __attribute__((unused));
    printf("%zu %zu %zu %u %d\n", sizeof(First), sizeof(Last), sizeof(struct Direct),
           (unsigned)a.value, ((int (NO_INLINE *)(int))next)(41));
    return 0;
}
