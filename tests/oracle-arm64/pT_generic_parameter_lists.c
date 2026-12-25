// covers: C11-6.5.1.1 C99-6.7.5.3
/* _Generic compares every parameter of a function type: its type, what it points to and the qualifiers there. The
 * default x86_64 back end does not, so this case is not in tests/oracle. */
#include <stdio.h>
#include <stdlib.h>

struct one { int a; };
struct two { int a; };
typedef int (*wide)(int, long);
typedef int (*text)(int, char *);
typedef wide (*pick)(int, char *);
typedef double (*other)(double, double);

#define SAME(e, ...) _Generic(e, int (*)(__VA_ARGS__): 1, default: 0)

static int f_wide(int a, long b) { return a + (int)b; }
static int f_text(int a, char *b) { return a + *b; }
static int f_const(int a, const char *b) { return a + *b; }
static int f_volatile(int a, volatile int *b) { return a + *b; }
static int f_record(int a, struct one *b) { return a + b->a; }
static int f_late(double a, int b, char *c, long d, int *e, float f, struct one *g, long h) {
    return (int)a + b + *c + (int)d + *e + (int)f + g->a + (int)h;
}
static int f_callback(int a, int b(double, char *)) { return a + (b != 0); }
static int f_stream(FILE *f, long n) { return f != 0 && n; }
static wide f_pick(int a, char *b) { return a && b ? f_wide : 0; }
static text table[sizeof(other)] = {f_text};
static struct { int n; text t[2]; } box = {1, {f_text, f_text}};
static struct { wide (*first)(double), second; volatile int *(*third)(int), *(*fourth)(int); } row = {0, f_wide, 0, 0};
static wide (*first)(double), second = f_wide;

int main(int argc, char **argv) {
    wide p = f_wide;
    printf("%d %d %d\n", _Generic(p, wide: 1, default: 0), SAME(p, int, long), SAME(p, int, char *));
    printf("%d %d %d\n", SAME(f_text, int, char *), SAME(f_text, int, int *), SAME(f_text, int, const char *));
    printf("%d %d %d\n", SAME(f_const, int, char const *), SAME(f_const, int, char *), SAME(f_wide, int, const long));
    printf("%d %d\n", SAME(f_volatile, int, int volatile *), SAME(f_volatile, int, int *));
    printf("%d %d\n", SAME(f_record, int, struct one *), SAME(f_record, int, struct two *));
    printf("%d %d %d\n", SAME(f_late, double, int, char *, long, int *, float, struct one *, long),
           SAME(f_late, double, int, char *, long, int *, float, struct one *, char *),
           SAME(f_late, double, int, char *, long, int *, float, struct two *, long));
    printf("%d %d\n", SAME(f_callback, int, int (*)(double, char *)), SAME(f_callback, int, int (*)(double, int *)));
    printf("%d %d %d\n", SAME(f_stream, FILE *, long), SAME(f_stream, void *, long), SAME(f_stream, long *, long));
    printf("%d %d\n", SAME(fputs, const char *, FILE *), SAME(fputs, const char *, void *));
    printf("%d %d\n", SAME(table[0], int, char *), SAME(box.t[1], int, char *));
    pick from = f_pick;
    printf("%d %d %d\n", _Generic(f_pick, pick: 1, default: 0), _Generic(f_pick(1, *argv), text: 1, wide: 2, default: 0),
           _Generic(from(1, *argv), text: 1, wide: 2, default: 0));
    printf("%d %d %d\n", SAME(row.second, int, long), SAME(second, int, long),
           _Generic(row.fourth, int *(*)(int): 1, volatile int *(*)(int): 2, default: 0));
    printf("%d %d\n", SAME(argc ? f_text : 0, int, char *), SAME((text)0, int, char *));
    return 0;
}
