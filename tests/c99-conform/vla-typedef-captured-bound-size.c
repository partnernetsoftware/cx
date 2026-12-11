// covers: C99-6.7.5.2 C99-6.5.3
#include <stdio.h>

static void examine(int bound) {
    typedef short Row[bound];
    int original = bound;
    bound += 2;
    Row data;
    data[original - 1] = 17;
    printf("%zu %d %d\n", sizeof data / sizeof data[0], data[original - 1], bound);
}

int main(void) {
    examine(3);
    examine(6);
    return 0;
}
