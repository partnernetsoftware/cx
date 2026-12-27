/* C99 5.2.4.1: 127 parameters and arguments. Give each slot its own
 * value. Actual types differ from the prototype across each mask boundary. */
#include <stdarg.h>
#define FOUR(F,n) F(n##0), F(n##1), F(n##2), F(n##3)
#define TEN(F,n) FOUR(F,n), F(n##4), F(n##5), F(n##6), F(n##7), F(n##8), F(n##9)
#define THIRTY(F) TEN(F,10), TEN(F,11), TEN(F,12)
#define SIXTY(F) THIRTY(F), TEN(F,13), TEN(F,14), TEN(F,15)
#define ALL(F) SIXTY(F), TEN(F,16), TEN(F,17), TEN(F,18), TEN(F,19), TEN(F,20), TEN(F,21), FOUR(F,22)
#define PARAM(n) int a##n
#define VALUE(n) n
#define CHECK(n) a##n != n
#define TEST10(n) (a##n##0 != n##0 || a##n##1 != n##1 || a##n##2 != n##2 || a##n##3 != n##3 || \
                   a##n##4 != n##4 || a##n##5 != n##5 || a##n##6 != n##6 || a##n##7 != n##7 || \
                   a##n##8 != n##8 || a##n##9 != n##9)
#define TEST30 (TEST10(10) || TEST10(11) || TEST10(12))
#define TEST60 (TEST30 || TEST10(13) || TEST10(14) || TEST10(15))

static int f33(THIRTY(PARAM), int x, int y, double z) {
    return TEST30 || x != 1 || y != 2 || z != 3.0;
}
static int f64(SIXTY(PARAM), int x, double y, float z, double t) {
    return TEST60 || x != 1 || y != 2.5 || z != 3.0f || t != 4.0;
}
#define SIGNATURE ALL(PARAM), double x, float y, int z
static int f127(SIGNATURE) {
    return TEST60 || TEST10(16) || TEST10(17) || TEST10(18) || TEST10(19) || TEST10(20) || TEST10(21) ||
           CHECK(220) || CHECK(221) || CHECK(222) || CHECK(223) || x != 7.0 || y != 8.5f || z != 9;
}
typedef struct { int value; } Item;
static int record(THIRTY(PARAM), int x, int y, Item item) {
    return TEST30 || x != 1 || y != 2 || item.value != 33;
}
static int var(int n, ...) {
    va_list ap;
    va_start(ap, n);
    int bad = 0;
    for (int i = 0; i < n; i++) if (va_arg(ap, int) != 100 + i) bad++;
    if (va_arg(ap, double) != 7.25 || va_arg(ap, int) != 99) bad++;
    va_end(ap);
    return bad;
}
int main(void) {
    int (*fp)(SIGNATURE) = f127;
    if (f33(THIRTY(VALUE), 1, 2, 3)) return 1;
    if (f64(SIXTY(VALUE), 1, 2.5, 3, 4)) return 2;
    if (f127(ALL(VALUE), 7, 8.5, 9.75)) return 3;
    if (fp(ALL(VALUE), 7, 8.5, 9.75)) return 4;
    if (var(124, ALL(VALUE), 7.25f, 99)) return 5;
    int (*vp)(int, ...) = var;
    if (vp(124, ALL(VALUE), 7.25f, 99)) return 6;
    Item it = {33};
    int (*rp)(THIRTY(PARAM), int, int, Item) = record;
    if (record(THIRTY(VALUE), 1, 2, it) || rp(THIRTY(VALUE), 1, 2, it)) return 7;
    return 0;
}
