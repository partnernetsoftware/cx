#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static int fmt_buf(char *dst, size_t cap, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(dst, cap, fmt, ap);
    va_end(ap);
    return n;
}

static int emit_both(FILE *fp, char *dst, size_t cap, const char *fmt, ...) {
    va_list ap1, ap2;
    va_start(ap1, fmt);
    va_copy(ap2, ap1);
    int n1 = vfprintf(fp, fmt, ap1);
    int n2 = vsnprintf(dst, cap, fmt, ap2);
    va_end(ap2);
    va_end(ap1);
    return n1 + n2;
}

int main(void) {
    char b1[64], b2[64];
    int r1 = fmt_buf(b1, sizeof b1, "buf=%d:%s", 7, "ok");
    int r2 = emit_both(stdout, b2, sizeof b2, "both=%d:%s\n", 42, "pass");
    printf("r1=%d b1=%s r2=%d eq=%d\n", r1, b1, r2, strcmp(b2, "both=42:pass\n") == 0);
    return 0;
}
