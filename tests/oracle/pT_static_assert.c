/* C11 6.7.10: _Static_assert at file scope, among declarations and statements, and between the members
   of structures and unions. */
#include <assert.h>
#include <stdio.h>

_Static_assert(sizeof(int) == 4, "int");
_Static_assert(1, "joined " "message");
_Static_assert((unsigned char)300 == 44, "narrow"); _Static_assert(-1 < 0, "sign");
_Static_assert(0xffffffffu == 4294967295LL, "unsigned");
_Static_assert((int)3.9 == 3 && 1.5 < 2.5, "floating operands");
static_assert(sizeof(long long) == 8, "macro of assert.h");

enum { WIDTH = 3, HEIGHT };
struct Head {
    _Static_assert(WIDTH == 3, "before the first member");
    int a;
    _Static_assert(sizeof(int) >= sizeof(char), "between");
    union {
        _Static_assert(HEIGHT == 4, "nested");
        short s;
        char c[4];
    };
    _Static_assert(1, "last");
};
union Mixed { char c; _Static_assert(1, "union"); long long wide; };
typedef struct { char tag; _Static_assert(sizeof(struct Head) == 8, "earlier type"); short v[]; } Tail;
_Static_assert(_Alignof(union Mixed) == 8, "alignment");

static int f(int n);
_Static_assert(sizeof(f(1)) == sizeof(int), "call operand");
static int f(int n) {
    _Static_assert(sizeof n == 4, "first in a body");
    int total = 0;
    _Static_assert(sizeof total == 4, "after a declaration");
    for (int i = 0; i < n; i++) {
        _Static_assert(1, "loop body");
        total += i;
        _Static_assert(1, "after a statement");
    }
    switch (n) {
    case 4: {
        _Static_assert(WIDTH < HEIGHT, "switch");
        total += 100;
    }
    default:
        break;
    }
    return total;
    _Static_assert(1, "after return");
}

int main(void) {
    struct Local { _Static_assert(1, "local record"); int x; } l = { 7 };
    struct Head h = { 1, { 2 } };
    enum { INNER = 5 };
    _Static_assert(INNER == 5, "local enumerator");
    const char *_Static_assertion = "identifier";
    printf("%d %d %d %d %s\n", f(4), f(3), l.x, h.a + h.s, _Static_assertion);
    printf("%d %d %d\n", (int)sizeof(struct Head), (int)sizeof(union Mixed), (int)sizeof(Tail));
    return 0;
}
