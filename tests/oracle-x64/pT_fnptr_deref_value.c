// covers: C99-6.3.2.1
/* *f of a pointer to function is the function and converts back to the same address; *p of a pointer to such a
 * pointer is the stored address. Nothing is called here. */
#include <stdio.h>

typedef char *(*str)(int);
typedef int (*num)(int);
static char text[4] = "abc";
static char *at(int i) { return text + i; }
static char *end(int i) { return text + 3 - i; }
static int one(int a) { return a + 1; }
static str names[2] = {at, end};
struct box { str s; str v[2]; num n[2]; };

int main(void) {
    str f = at;
    str *p = names;
    num n = one;
    struct box b = {at, {end, at}, {one, one}}, *o = &b;
    printf("%d\n", *f == at);
    printf("%d\n", *names[1] == end);
    printf("%d\n", *n == one);
    printf("%d %d\n", *p == at, p[1] == end);
    printf("%d %d\n", *o->s == at, *b.s == at);
    printf("%d %d\n", *o->v[0] == end, *b.v[1] == at);
    printf("%d\n", *o->n[1] == one);
    return 0;
}
