/* Same GP spills and XMM0 as darwin-x64-snprintf.cx; direct imports enable the Linux loader. */
#include <stdio.h>
#include <string.h>

extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
typedef int (*format_fn)(char *, size_t, const char *, ...);

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    void *h = dlopen("libc.so.6", 2);
    if (!h) return 3;
    format_fn fmt = (format_fn)dlsym(h, "snprintf");
    if (!fmt) return 4;
    char b[64] = {0};
    if (!strcmp(argv[1], "mixed")) {
        int n = fmt(b, sizeof b, "%d%d%d %.2f %.2f %d%d%d%d", 1, 2, 3, 2.5, -4.25, 4, 5, 6, 7);
        printf("SNPRINTF stack_args=4 shape=mixed n=%d buffer=[%s]\n", n, b);
        return n == 19 && !strcmp(b, "123 2.50 -4.25 4567") ? 0 : 9;
    }
    if (!strcmp(argv[1], "0")) {
        int n = fmt(b, sizeof b, "%d%d%d %.2f", 1, 2, 3, 9.5);
        printf("SNPRINTF stack_args=0 n=%d buffer=[%s]\n", n, b);
        return n == 8 && !strcmp(b, "123 9.50") ? 0 : 7;
    }
    if (!strcmp(argv[1], "1")) {
        int n = fmt(b, sizeof b, "%d%d%d%d %.2f", 1, 2, 3, 4, 9.5);
        printf("SNPRINTF stack_args=1 n=%d buffer=[%s]\n", n, b);
        return n == 9 && !strcmp(b, "1234 9.50") ? 0 : 8;
    }
    if (!strcmp(argv[1], "3")) {
        int n = fmt(b, sizeof b, "%d%d%d%d%d%d %.2f", 1, 2, 3, 4, 5, 6, 9.5);
        printf("SNPRINTF stack_args=3 n=%d buffer=[%s]\n", n, b);
        return n == 11 && !strcmp(b, "123456 9.50") ? 0 : 5;
    }
    if (strcmp(argv[1], "4")) return 1;
    int n = fmt(b, sizeof b, "%d%d%d%d%d%d%d %.2f", 1, 2, 3, 4, 5, 6, 7, 9.5);
    printf("SNPRINTF stack_args=4 n=%d buffer=[%s]\n", n, b);
    return n == 12 && !strcmp(b, "1234567 9.50") ? 0 : 6;
}
