/* The text of the long double form is 18000 bytes of the caller's stack. check-linux-threads runs this with a
   stack that has room for it, and with one where only the other forms fit: Tape stops by name before it writes. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int longest(void) {
    static char b[8192];
    int n = snprintf(b, sizeof b, "%.2Lf|%Lg|%.1000Lf|%s", 2.5L, -0.125L, 1.0L, "end");
    return n != 1018 || memcmp(b, "2.50|-0.125|1.000", 17) || strcmp(b + n - 5, "0|end");
}

int main(void) {
    char b[64];
    snprintf(b, sizeof b, "%s %d %f", "x", 7, 2.5);
    if (strcmp(b, "x 7 2.500000")) return 1;
    write(1, "short\n", 6);
    if (longest()) return 2; /* this call needs about 27 KiB */
    write(1, "long\n", 5);
    return 0;
}
