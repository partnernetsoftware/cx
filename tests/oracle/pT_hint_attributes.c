/* Attributes that only advise the optimizer or the reader of a warning: in each place, alone and in a list, with
 * underscores and with arguments, the program does the same. */
#include <stdio.h>
#include <stdlib.h>

#define PLACES(name, ...) \
    __attribute__((__VA_ARGS__)) static int before_##name(int x) { return x + 1; } \
    static __attribute__((__VA_ARGS__)) int inside_##name(int x) { return before_##name(x) + 1; } \
    static int after_##name(int x) __attribute__((__VA_ARGS__)); \
    static int after_##name(int x) { return inside_##name(x) + 1; }

PLACES(used, used)
PLACES(cold, cold)
PLACES(hot, hot)
PLACES(deprecated, deprecated)
PLACES(deprecated_for, deprecated("use another (or none)"))
PLACES(pure, pure)
PLACES(nothrow, nothrow)
PLACES(leaf, leaf)
PLACES(flatten, flatten)
PLACES(noclone, noclone)
PLACES(artificial, artificial)
PLACES(unused_result, warn_unused_result)
PLACES(no_instrument, no_instrument_function)
PLACES(optimize, optimize("O2"))
PLACES(visibility, visibility("hidden"))
PLACES(underscores, __used__, __cold__, __visibility__("default"))
PLACES(list, used, noinline, unused, nothrow)

#define POINTERS(name, ...) \
    __attribute__((__VA_ARGS__)) static void *ptr_##name(void *p, unsigned long n) { return n ? p : malloc(1); } \
    static void *late_##name(void *, unsigned long) __attribute__((__VA_ARGS__)); \
    static void *late_##name(void *p, unsigned long n) { return ptr_##name(p, n); }

POINTERS(malloc, malloc)
POINTERS(returns_nonnull, returns_nonnull)
POINTERS(nonnull, nonnull)
POINTERS(nonnull_first, nonnull(1))
POINTERS(alloc_size, alloc_size(2))
POINTERS(alloc_both, malloc, alloc_size(2), __nonnull__((1)))

__attribute__((format(printf, 1, 2))) static int text(const char *format, ...) { return format[0]; }
static int more(const char *format, ...) __attribute__((__format__(__printf__, 1, 2), cold));
static int more(const char *format, ...) { return format[1]; }

static int object __attribute__((used)) = 3;
__attribute__((visibility("hidden"))) int shared = 4;
static __attribute__((deprecated)) const int row[2] = {5, 6};
static struct { int a __attribute__((deprecated)); int b; } record = {7, 8};

int main(void) {
    int sum = 0;
#define ADD(name) printf(#name " %d\n", after_##name(10)); sum += after_##name(1);
    ADD(used) ADD(cold) ADD(hot) ADD(deprecated) ADD(deprecated_for) ADD(pure) ADD(nothrow) ADD(leaf) ADD(flatten)
    ADD(noclone) ADD(artificial) ADD(unused_result) ADD(no_instrument) ADD(optimize) ADD(visibility) ADD(underscores) ADD(list)
    char room[4];
#define SAME(name) printf(#name " %d\n", late_##name(room, 1) == (void *)room);
    SAME(malloc) SAME(returns_nonnull) SAME(nonnull) SAME(nonnull_first) SAME(alloc_size) SAME(alloc_both)
    printf("%c %c %d\n", text("t%d", 1), more("um"), sum);
    printf("%d %d %d %d %d\n", object, shared, row[0] + row[1], record.a, record.b);
    printf("%d %d\n", (int)sizeof record, (int)__alignof__(object));
    return 0;
}
