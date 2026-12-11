// covers: C99-6.5.3
#include <stdio.h>
static int calls;
static double bump(void) { ++calls; return 1.0; }
int main(void) {
    int i = 0, values[2] = {8, 9};
    size_t a = sizeof values[i++];
    size_t b = sizeof(bump());
    size_t c = sizeof(i = 1);
    printf("%d %d %d / %d %d\n", a == sizeof(int), b == sizeof(double), c == sizeof(int), i, calls);
    return 0;
}
