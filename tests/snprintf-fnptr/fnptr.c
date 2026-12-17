// covers: CX-S-2
/* snprintf reached through a function pointer formats like a direct call:
   length modifiers, flags, precision and (nil), from a local, a global, a
   static and an array element pointer. */
#include <stddef.h>
#include <stdio.h>

typedef int (*fmt_fn)(char *, size_t, const char *, ...);
fmt_fn global_fn;
static fmt_fn static_fn;

static void show(const char *what, fmt_fn fn) {
    char b[96];
    int n = fn(b, sizeof b, "%hhd|%hu|%lu|%lld|%#o|%#x|%.3d|%+d|% d|%-4d|%04d|%p",
               300, 70000, 5UL, -6LL, 8u, 255u, 7, 9, 10, 11, -12, (void *)0);
    printf("%s %d [%s]\n", what, n, b);
    n = fn(b, 6, "%s-%c-%u", "abcdef", 'q', 4000000000u);
    printf("%s trunc %d [%s]\n", what, n, b);
}

int main(void) {
    fmt_fn local_fn = snprintf;
    global_fn = snprintf;
    static_fn = snprintf;
    fmt_fn table[2] = { snprintf, snprintf };
    show("local", local_fn);
    show("global", global_fn);
    show("static", static_fn);
    show("array", table[1]);
    return 0;
}
