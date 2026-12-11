// covers: C99-6.5.16
/* C99 6.5.13/6.5.14: trace which calls run and in which order. */
#include <stdio.h>

static int log_digits;
static int mark(int digit, int result) {
    log_digits = 10 * log_digits + digit;
    return result;
}

int main(void) {
    int value = 7;
    int a = (mark(1, 0) && (value = mark(2, 4))) || mark(3, 9);
    int b = (mark(4, 1) || (value = mark(5, 8))) && (value = mark(6, 2));
    printf("%d %d %d %d\n", a, b, value, log_digits);
    return 0;
}
