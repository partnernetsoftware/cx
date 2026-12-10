#include <stdio.h>

static int (*writer)(FILE *, const char *, ...) = &fprintf;

int main(void) {
    int n0 = writer(stdout, "zero\n");
    int n1 = writer(stdout, "%s %.2f %d %c\n", "reg", 1.25, 7, 'X');
    int n2 = writer(stderr, "%d %d %d %d %.1f %s\n", 1, 2, 3, 4, 2.5, "stack");
    fflush(stdout);
    writer(stdout, "counts %d %d %d\n", n0, n1, n2);
    return 0;
}
