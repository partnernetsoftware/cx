// covers: C99-6.10.1 C99-6.10.2 C99-6.10.3.1 C99-6.10.3.2 C99-6.10.3.3 C99-6.10.3.4
/* The name of a macro met in its own expansion is not expanded by a later scan either. */
#include <stdio.h>

#define ID(x) x
#define TWICE(x) ID(x) * 2
#define PAIR(a, b) a, b
#define ALL(...) ID(ID(__VA_ARGS__))
#define STR_(...) #__VA_ARGS__
#define STR(...) STR_(__VA_ARGS__)
#define GLUE_(a, b) a##b
#define GLUE(a, b) GLUE_(a, b)
#define LATE(m) m (3)

static int object = 5, first = 1, second = 2, tail = 7, x_y = 40;
static int call(int v) { return v * 10; }
static int x_call(int v) { return v * 100; }
struct s { int object; };

#define object (object + 1)
#define first second + 10
#define second first + 100
#define call(v) (call(v) + 1)
#define bare call
#define x_y (x_y + 3)
#define y y
#define self self
#define tail 1 + tail
#define header <stddef.h>
#define stddef stddef
#define zero (zero + 1)

#include ID(header)
#include ID(ID(header))

#if ID(zero) != 1 || ID(ID(zero)) != 1 || zero != 1
#error a painted name is 0 in a condition
#endif

int main(void) {
    int self = 9;
    size_t n = 2;
    printf("%d %d %d %d\n", object, ID(object), ID(ID(object)), ALL(object));
    printf("%d %d %d\n", TWICE(object), ID(object + object), ID((object)));
    printf("%d %d %d\n", PAIR(object, ID(object)), ALL(ID(object)));
    printf("%d %d %d %d\n", first, ID(first), ID(second), TWICE(first));
    printf("%d %d %d\n", call(2), ID(call(2)), ID(ID(call(call(2)))));
    printf("%d %d %d %d\n", ID(bare)(2), LATE(bare), LATE(ID(bare)), LATE(call));
    printf("%d %d %d\n", tail, ALL(tail), ID(ID(tail)));
    /* ## makes a new name, and that one is expanded */
    printf("%d %d\n", GLUE(x_, y), GLUE(x_, call)(2));
    printf("%d %d %d\n", self, ID(self), (int)ID(n));
    puts(STR(object) STR(ID(object)) STR(ID(first), ID(call(1))));
    puts(STR(self) STR(ID(self)self) STR( ID(self) + self ));
#undef object
    struct s s = {ID(object)};
#define object object
    printf("%d %d\n", s.object, ID(s.object) + ID(ID(object)));
    return 0;
}
