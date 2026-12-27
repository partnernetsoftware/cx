/* 900 objects at file scope, more than 16384 uses of their addresses, and the last ones by size and through pointers */
#include <stdio.h>
#define TEN(X, n) X(n##0) X(n##1) X(n##2) X(n##3) X(n##4) X(n##5) X(n##6) X(n##7) X(n##8) X(n##9)
#define HUNDRED(X, n) TEN(X, n##0) TEN(X, n##1) TEN(X, n##2) TEN(X, n##3) TEN(X, n##4) TEN(X, n##5) TEN(X, n##6) TEN(X, n##7) TEN(X, n##8) TEN(X, n##9)
#define ALL(X) X(1) X(2) X(3) X(4) X(5) X(6) X(7) X(8) X(9)
#define OBJECT(n) int g##n = n;
#define OBJECTS(h) HUNDRED(OBJECT, h)
ALL(OBJECTS)
static struct { char c; long long v[3]; } late[2] = {{1, {2, 3, 4}}, {5, {6, 7, 8}}};
static short row[2][5];
static int *at_998 = &g998;
#define USE(n) g##n += g##n + g##n - g##n; g##n -= g##n - n; s += g##n + g##n; g##n++; g##n ^= g##n & 1; s ^= g##n; s += g##n; s ^= g##n; s += g##n; s ^= g##n; s += g##n; s ^= g##n;
#define SUM(h) static unsigned sum##h(void) { unsigned s = h; HUNDRED(USE, h) return s; }
ALL(SUM)
#define CALL(h) printf("%u\n", sum##h());
int main(void) {
    ALL(CALL)
    printf("%d %d %d\n", g100, g555, g999);
    int *p = &g987;
    long long *q = late[1].v;
    short (*r)[5] = row + 1;
    *p = 40;
    p[0] += g986;
    ++*at_998;
    q[2] += *q;
    q++;
    (*r)[4] = 9;
    printf("%d %d %d %d\n", g986, g987, g988, *p);
    printf("%d %d %d\n", g997, g998, g999);
    printf("%lld %lld %lld %lld\n", late[0].v[2], late[1].v[0], late[1].v[2], *q);
    printf("%d %d\n", row[1][4], row[0][4]);
    printf("%d %d %d %d %d\n", (int)sizeof g999, (int)sizeof late, (int)sizeof *late, (int)sizeof row, (int)sizeof *r);
    return 0;
}
