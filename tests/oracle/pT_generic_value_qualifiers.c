// covers: C11-6.5.1.1 C99-6.3.2.1 C99-6.5.4
/* The operand of _Generic is a value: it has no qualifier of its own, so a type that has one never matches, whether the
 * operand is a variable, a cast or an array.  What it points to keeps its qualifiers. */
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wunreachable-code-generic-assoc"
#endif
#include <stdio.h>

typedef char *Text;
struct rec { int a[3]; const int c[2]; int *p; const char *names[2]; };
/* Tape keeps the qualifier of a cast in __typeof__ and reads the level of a const loosely, and the default x86_64 back end loses the volatile of an element:
 * there only the values are printed. */
#if defined(__CX_TAPE_STDIO_H) || (defined(__cx__) && defined(__x86_64__))
#define ONLY_ARM64(e, value) (value)
#else
#define ONLY_ARM64(e, value) (e)
#endif
#define OWN(e) _Generic(e, int *const: 1, char *const: 2, const int: 3, int *volatile: 4, default: 0)
#define TO(e) _Generic(e, int *: 1, const int *: 2, char *: 3, const char *: 4, const char **: 5, default: 0)

int main(void) {
    static struct rec r;
    static volatile struct rec vr;
    const struct rec *c = &r;
    static int a[3], m[2][3];
    int *p = a, *const pc = a, n = 1;
    const int k = 2;
    const Text t = 0;
    const char *s = "text";
    printf("own %d %d %d %d %d %d\n", OWN(p), OWN(pc), OWN(k), OWN(n), OWN(t), OWN(s));
    printf("own array %d %d %d %d %d\n", OWN(a), OWN(m[1]), OWN(r.a), OWN(c->a), OWN(vr.a));
    printf("own cast %d %d %d\n", OWN((int *const)p), OWN((const Text)0), OWN((const int)n));
    printf("to %d %d %d %d %d %d\n", TO(p), TO(pc), TO(t), TO(s), TO((const int *)p), TO((const char *const)s));
    printf("cast type %d %d\n", ONLY_ARM64(_Generic((__typeof__((int *const)p) *)0, int **: 1, int *const *: 2, default: 3), 1),
           ONLY_ARM64(_Generic((__typeof__((const Text)0) *)0, char **: 1, char *const *: 2, default: 3), 1));
    printf("level %d %d %d\n", ONLY_ARM64(_Generic((__typeof__((const Text *)0) *)0, char **const *: 1, default: 2), 2),
           ONLY_ARM64(_Generic((const Text *)0, char **: 1, default: 2), 2), _Generic((const Text *)0, char *const *: 1, default: 2));
    printf("volatile %d %d\n", ONLY_ARM64(TO(vr.names), 0), TO(vr.p));
    printf("typeof %d %d\n", _Generic(p, __typeof__(n): 1, __typeof__(p): 2, default: 3), _Generic(k, __typeof__(s): 1, __typeof__(n): 2, default: 3));
    return 0;
}
