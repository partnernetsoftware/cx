/* C 7.2: assert is redefined by each inclusion of <assert.h> according to
   NDEBUG at that point. With NDEBUG the argument is not evaluated (it need
   not even name a declared object); without it the argument is evaluated. */
#include <stdio.h>

static int calls;
static int bump(void) { return ++calls; }

#define NDEBUG 1
#include <assert.h>
static int off_first(void) { assert(bump() == 99); return calls; }
static int off_undeclared(void) { assert(never_declared_anywhere > 0); return 3; }

#undef NDEBUG
#include <assert.h>
static int on_again(void) { assert(bump() == 1); return calls; }

/* Defining NDEBUG without re-including keeps the previous definition. */
#define NDEBUG
static int still_on(void) { assert(bump() == 2); return calls; }

#include <assert.h>
static int off_again(void) { assert(bump() == 99); return calls; }

int main(void) {
    int a = off_first();
    int b = off_undeclared();
    int c = on_again();
    int d = still_on();
    int e = off_again();
    printf("%d %d %d %d %d\n", a, b, c, d, e);
    return 0;
}
