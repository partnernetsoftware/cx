/* A variadic main, records without members beside variadic arguments, and callbacks with long names, in a program that
 * names the loader: on Tape its variadic functions then read the words of the caller, and its functions held as values
 * have an entry for host code. */
#include <stdarg.h>
#include <stdio.h>

#ifdef __linux__
extern void *dlopen(const char *, int);
#else
#define dlopen(name, mode) ((void *)0)
#endif
struct Empty {};
typedef int (*Two)(int, double);

static int digits(int n, ...) {
    va_list ap;
    va_start(ap, n);
    int x = va_arg(ap, int), y = va_arg(ap, int);
    va_end(ap);
    return n * 100 + x * 10 + y;
}

static int after_empty(int b, struct Empty e, ...) {
    va_list ap;
    va_start(ap, e);
    int x = va_arg(ap, int);
    va_end(ap);
    return b * 10 + x;
}

static int empty_first(struct Empty e, int b, ...) {
    va_list ap;
    va_start(ap, b);
    int x = va_arg(ap, int);
    va_end(ap);
    return b * 10 + x;
}

static int fixed(int a, struct Empty e, int b, int c) { return a * 100 + b * 10 + c; }

static int a_callback_whose_name_leaves_no_room_for_the_shape_of_its_entry(int a, double b) { return a + (int)(b * 2); }

/* The shape of its entry leaves little room for a name, and the array in the body makes its label longer: found when
 * the initializer below is stored, after the bodies. */
struct Tiny { signed char a; };
struct Row { float a; long long b; double c; };
typedef unsigned long long (*Many)(int, int, long long, struct Row, struct Tiny, struct Row, unsigned char, struct Row, struct Row,
                                   struct Row, float, long long, int, struct Tiny, struct Tiny);
static unsigned long long many(int a, int b, long long c, struct Row d, struct Tiny e, struct Row f, unsigned char g, struct Row h,
                               struct Row i, struct Row j, float k, long long l, int m, struct Tiny n, struct Tiny o);
static Many only = many;

int main(int argc, ...) {
    va_list ap;
    va_start(ap, argc);
    char **argv = va_arg(ap, char **);
    va_end(ap);
    struct Empty e;
    int (*p)(int, struct Empty, int, int) = fixed;
    Two q = a_callback_whose_name_leaves_no_room_for_the_shape_of_its_entry;
    printf("%d %d\n", argc, argv && argv[0] && !argv[argc]);
    printf("%d %d %d %d\n", digits(1, e, 2, e, 3) == 123, digits(1, 2, e, e, 3, e) == 123, after_empty(5, e, 6), empty_first(e, 7, 8));
    printf("%d %d\n", fixed(1, e, 2, 3), p(4, e, 5, 6));
    struct Tiny t = {1};
    struct Row w = {1.5f, 2, 3};
    printf("%d %d %d\n", q(3, 1.5), (int)only(1, 2, 3, w, t, w, 4, w, w, w, 2.5f, 5, 6, t, t), argc > 5 && dlopen("none", 1));
    return 0;
}

static unsigned long long many(int a, int b, long long c, struct Row d, struct Tiny e, struct Row f, unsigned char g, struct Row h,
                               struct Row i, struct Row j, float k, long long l, int m, struct Tiny n, struct Tiny o) {
    int v[1 + (a & 3)];
    v[0] = m;
    return (unsigned long long)(a + b + c + d.b + e.a + f.b + g + h.b + i.b + j.b + (int)(k + d.a + j.c) + l + v[0] + n.a + o.a);
}
