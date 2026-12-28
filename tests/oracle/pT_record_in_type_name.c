/* A structure or union defined inside a type name (C99 6.7.6). */
#include <stddef.h>
#include <stdio.h>
#define ZERO_OR_NO_TYPE(e) (sizeof(struct { char z; int : -!!(e); }) * 0)
enum { ONE = sizeof(struct { char c; }), SIXTEEN = _Alignof(struct { int a; } __attribute__((aligned(16)))) };
static int sized[sizeof(union { int a; long b; })];
static int again(int n) {
    for (int i = 0; i < 2; i++) {
        n += sizeof(struct T { int a[2]; });
        { n += sizeof(struct T { char c; }); }
        n += sizeof(struct T);
    }
    return n;
}
int main(void) {
    int raw[] = {7, 8};
    struct { int a; } other = {5};
    printf("%d %d %d\n", ONE, SIXTEEN, (int)(sizeof sized / sizeof *sized));
    printf("%d %d\n", (int)offsetof(struct { char c; double d; }, d), (int)__builtin_offsetof(struct { char a; long b; }, b));
    printf("%d %d\n", (*(struct { int a, b; } *)raw).b, ((struct { int a, b; }){1, 2}).b);
    printf("%d %d %d\n", (int)sizeof(struct { char c[3]; }[2]), other.a, (int)ZERO_OR_NO_TYPE(0));
    printf("%d %d\n", again(0), again(1));
    return 0;
}
