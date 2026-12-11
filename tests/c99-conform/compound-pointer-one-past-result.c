// covers: C99-6.5.16 C99-6.5.6
#include <stddef.h>
#include <stdio.h>

static int select_value(int *base, ptrdiff_t n) {
    int *cursor = base;
    int *end = (cursor += n);
    int *one = (cursor -= n - 1);
    return *one + 10 * (int)(end - cursor);
}

int main(void) {
    int data[5] = {3, 7, 11, 13, 17};
    printf("%d %d\n", select_value(data, 5), select_value(data, 3));
    return 0;
}
