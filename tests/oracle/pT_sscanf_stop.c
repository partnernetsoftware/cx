/* cx's sscanf contract: an unknown directive stops the scan; a null
 * input or format returns EOF. ISO C does not specify these calls, so
 * use matching and input failures as the portable reference instead. */
#include <stdio.h>

#ifdef __UNISA__
#define STOP "%q"
#define OTHER "%*3Q"
#define BEFORE_READ ""
#define EMPTY_INPUT ((const char *)0)
#define EMPTY_FORMAT ((const char *)0)
#else
#define STOP "!"
#define OTHER "!"
#define BEFORE_READ "3"
#define EMPTY_INPUT ""
#define EMPTY_FORMAT "%d"
#endif

static int calls;
static int *destination(int *p) { calls++; return p; }
static int scan(const char *input, const char *fmt, int *p) {
    return sscanf(input, fmt, p);
}

int main(void) {
    int a = -7, b = -8, n = -9;
    int r = sscanf("2", STOP "%d", destination(&a));
    printf("first %d %d %d\n", r, a, calls);
    r = sscanf("12 34", "%d%n" STOP "%d", &a, &n, destination(&b));
    printf("prefix %d %d %d %d %d\n", r, a, n, b, calls);
    r = sscanf("3", OTHER "%d", &b);
    printf("suppressed %d %d\n", r, b);
    r = scan("3", STOP "%d", &b);
    printf("runtime %d %d\n", r, b);
    r = scan(BEFORE_READ, OTHER, &b);
    printf("before-read %d %d\n", r, b);
    char word[4] = "---";
    r = sscanf("ab2", "%2[a-z]" STOP "%d", word, &b);
    printf("set %d %s %d\n", r, word, b);
    r = sscanf(EMPTY_INPUT, "%d", destination(&b));
    printf("input %d %d %d\n", r, b, calls);
    r = scan(EMPTY_INPUT, "%d", &b);
    printf("indirect %d %d\n", r, b);
    r = sscanf("", EMPTY_FORMAT, &b);
    printf("format %d %d\n", r, b);
    r = sscanf("1", "%*d%n%d", &n, &b);
    printf("end %d %d %d\n", r, n, b);
    return 0;
}
