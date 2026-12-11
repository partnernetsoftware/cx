// covers: C99-6.3.1.1 C99-6.5.2.2 C99-6.7.2.1
#include <stdio.h>
#include <stdarg.h>

struct Bits { signed int s : 4; unsigned int u : 5; };

static void emit(int ignored, ...) {
    va_list ap;
    va_start(ap, ignored);
    int s = va_arg(ap, int);
    int u = va_arg(ap, int);
    va_end(ap);
    printf("%d %d\n", s, u);
}

int main(void) {
    struct Bits b = {-4, 31};
    emit(0, b.s, b.u);
    return 0;
}
