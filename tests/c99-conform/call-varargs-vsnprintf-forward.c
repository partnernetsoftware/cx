// covers: C99-7.15 C99-6.5.2.2
#include <stdarg.h>
#include <stdio.h>

static int append(char *dst, size_t cap, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int n = vsnprintf(dst, cap, fmt, args);
    va_end(args);
    return n;
}

int main(void) {
    char buf[8] = {0};
    int n = append(buf, sizeof buf, "%d:%s:%.1f", 7, "abc", 1.5);
    printf("%d [%s] %d\n", n, buf, buf[7]);
    return 0;
}
