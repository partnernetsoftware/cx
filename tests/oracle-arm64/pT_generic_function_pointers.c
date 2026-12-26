// covers: C11-6.5.1.1
/* _Generic on pointers to functions: forms that default arm64 decides as gcc does and default x86_64 does not.
 * They changed when the calls through such pointers were reworked for v0.5.156, and that was taken back. */
#include <stdint.h>
#include <stdio.h>

typedef int (*cb)(int);
struct holder { int (**m)(int); };
static const struct holder held;
static int first(int *x) { return *x; }
static int one(int x) { return x; }
char *text;
__typeof__(text) name(void) { return "a"; }

int main(void) {
    enum sign { NEGATIVE = -1 };
    int n = 1;
    void (*by_enum)(enum sign) = 0;
    void (*by_char)(signed char *) = 0;
    int (*by_pointer)(__typeof__(&n)) = first;
    cb table[2] = {0, 0};
    __typeof__(table[0]) *step = table;
    const cb constant = one;
    cb plain = one;
    volatile cb changing = one;
    printf("%d\n", _Generic(by_enum, void (*)(enum sign): 1, default: 90));
    printf("%d\n", _Generic(by_char, void (*)(int8_t *): 1, default: 0));
    printf("%d\n", _Generic(by_pointer, int (*)(int *): 1, default: 0));
    printf("%d %d\n", _Generic(step, int (**)(int): 1, default: 0), _Generic(held.m, int (**)(int): 1, default: 0));
    printf("%d\n", _Generic(name, char *(*)(void): 1, default: 0));
    printf("%d %d %d %d\n", _Generic(constant, const cb: 1, default: 2), _Generic(plain, const cb: 1, default: 2),
           _Generic(changing, volatile cb: 1, default: 2), _Generic(one, const cb: 1, default: 2));
    printf("%d %d\n", _Generic(constant, int (*const)(int): 1, default: 2), _Generic(&constant, cb *: 1, default: 2));
    printf("%d %d\n", _Generic(one, int (*)(double): 1, default: 2), _Generic(first, int (*)(int): 1, default: 2));
    return 0;
}
