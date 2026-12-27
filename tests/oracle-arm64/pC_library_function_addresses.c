/* The address of a library function that the compiler writes in place: as a value, in a static table, as an argument. */
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct ops {
    int (*compare)(const char *, const char *);
    void *(*copy)(void *, const void *, size_t);
    int (*class)(int);
    double (*real)(double);
};
static struct ops table[] = {{strcmp, memcpy, isalpha, sin}, {0, memmove, toupper, sqrt}, {&strcmp, 0, isxdigit, floor}};
static int (*const ctypes[])(int) = {isalpha, isdigit, isalnum, isspace, isxdigit, tolower, &toupper};
static double (*const reals[])(double) = {sin, cos, tan, asin, acos, atan, sinh, cosh, tanh, exp, log, sqrt, floor, ceil, round, fabs};
static int (*const at_end)(void (*)(void)) = atexit;
static void *(*const get)(size_t) = malloc;
static void *(*const get_zero)(size_t, size_t) = calloc;
static void *(*const get_more)(void *, size_t) = realloc;
static void (*const put)(void *) = free;
static size_t (*const length)(const char *) = strlen;
static char *(*find)(const char *, int) = strchr;
static char *(*find_last)(const char *, int) = strrchr;
static char *(*find_text)(const char *, const char *) = strstr;
static int (*number)(const char *) = atoi;
static double (*power)(double, double) = pow;

static void done(void) { puts("done"); }
static int apply(int (*f)(int), int c) { return f(c); }
static long send(ssize_t (*to)(int, const void *, size_t), const char *text) { return (long)to(1, text, strlen(text)); }

int main(int argc, char **argv) {
    char text[16];
    void *(*copy)(void *, const void *, size_t) = argc > 5 ? memmove : memcpy;
    void *(*fill)(void *, int, size_t) = memset;
    int (*same)(const void *, const void *, size_t) = memcmp;
    void *(*search)(const void *, int, size_t) = memchr;
    int (*first)(const char *, const char *, size_t) = strncmp;
    char *(*string)(char *, const char *) = strcpy;
    void (*quit)(int) = exit;
    void (*stop)(void) = argc > 5 ? abort : done;
    int (*files[])(const char *, int) = {access};
    (void)argv;
    table[1].compare = strcmp;
    copy(text, "hello", 6);
    table[0].copy(text + 1, "a", 1);
    printf("%s %d %d %c %.3f %.1f\n", text, table[0].compare("a", "a"), table[1].compare("b", "a") > 0,
           apply(table[1].class, 'q'), table[0].real(1.0), table[1].real(16.0));
    printf("%d %d %d %d\n", table[1].compare == strcmp, table[2].compare == table[0].compare, copy == memcpy, table[0].copy == copy);
    for (int i = 0; i < (int)(sizeof ctypes / sizeof ctypes[0]); i++)
        printf("%d%d ", ctypes[i]('b') != 0, ctypes[i](' ') != 0);
    puts("");
    for (int i = 0; i < (int)(sizeof reals / sizeof reals[0]); i++) printf("%.3f ", reals[i](0.625));
    printf("%.3f\n", power(2, 0.5));
    fill(text, 'x', 3);
    printf("%s %d %d %d\n", text, same(text, "xxx", 3), search(text, 'l', 5) == text + 3, first("abc", "abd", 2));
    string(text, "a-b-c");
    printf("%s %s %s %s %d\n", text, find(text, '-'), find_last(text, '-'), find_text(text, "b-"), number("42x"));
    printf("%d %d\n", (int)length("four"), files[0]("/", 0));
    /* the name has the type of the function, and * leaves it as it is */
    printf("%d %d %d\n", _Generic(strcmp, int (*)(const char *, const char *): 1, default: 0),
           _Generic(memcpy, void *(*)(void *, const void *, size_t): 1, default: 0),
           _Generic(sqrt, double (*)(double): 1, default: 0));
    printf("%.3f %.3f %.3f %c %c\n", (argc > 5 ? cos : sin)(0.5), _Generic(argc, double: cos, default: floor)(2.5),
           (*power)(2.0, 3.0) + (**pow)(2.0, 2.0), *(*strchr)("abc", 'b'), *(argc > 5 ? strrchr : strchr)("abc", 'c'));
    copy = *memcpy;
    find = **strchr;
    printf("%d %d %d\n", copy == memcpy, find == strchr, get == *malloc);
    fflush(stdout);
    char *more = get_more(string(get(4), "ok\n"), 64), *zero = get_zero(2, 2);
    printf("%ld", send(write, more));
    printf(" %d\n", zero[3]);
    put(more);
    put(zero);
    at_end(done);
    stop();
    quit(argc > 9);
    return 5;
}
