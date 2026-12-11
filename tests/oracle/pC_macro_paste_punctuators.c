// covers: C99-6.10.3 C99-6.5.16
#include <stdio.h>

#define GLUE(a, b) a %:%: b
#define JOIN(a, b) a ## b
#define EXPAND(a, b) JOIN(a, b)
#define OP(x, a, b, y) ((x) GLUE(a, b) (y))
#define LT <
#define ENTRY1 INC
#define INC(n) ((n) + 7)
#define CALL(n, x) GLUE(ENTRY, n)(x)
#define CONST1 23
#define OBJECT CONST %:%: 1
#define SPELL(x) %:x
#define TWO_PLUS(a, b) 7 + a ## b 2
#define RAW 9
#define RAW2 13

int main(void) {
    unsigned value = 3;
    unsigned a = OP(value, <<, =, 3);
    unsigned b = OP((value), >, >=, 1);
    unsigned c = OP(value, |, =, 16);
    int eq = value GLUE(=, =) 28u;
    int order = 2 EXPAND(LT, =) 3;
    int and = eq GLUE(&, &) order;
    int raw = JOIN(RAW, 2);
    int left = GLUE(, CONST1);
    int right = GLUE(CONST1, );
    const char *spelling = SPELL(a + b);
    int i = 0;
    int v[2] = {4, 9};
    int old = OP(v[i++], +, =, 3);
    printf("%d %d %d %d\n", old, i, v[0], v[1]);
    printf("%u %u %u %u %d %d %d %d %d %d %d %s\n",
           a, b, c, value, and, raw, left, right, OBJECT, CALL(1, 4), TWO_PLUS(, +), spelling);
    return 0;
}
