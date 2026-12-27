/* 600 typedef names in one block, the last ones used (C99 6.2.1p4): the names of a block had 538 places. */
int printf(const char *, ...);

#define TEN(m, n) m(n##0) m(n##1) m(n##2) m(n##3) m(n##4) m(n##5) m(n##6) m(n##7) m(n##8) m(n##9)
#define HUNDRED(m, n) \
    TEN(m, n##0) TEN(m, n##1) TEN(m, n##2) TEN(m, n##3) TEN(m, n##4) \
    TEN(m, n##5) TEN(m, n##6) TEN(m, n##7) TEN(m, n##8) TEN(m, n##9)
#define NAME(n) typedef pair name##n;

typedef struct { short a, b; } pair;

int main(void) {
    HUNDRED(NAME, 1) HUNDRED(NAME, 2) HUNDRED(NAME, 3) HUNDRED(NAME, 4) HUNDRED(NAME, 5) HUNDRED(NAME, 6)
    name100 first = { 1, 2 };
    name699 last = { 3, 4 };
    first = last;
    printf("%d %d %d\n", first.a, first.b, (int)sizeof(name538));
    return 0;
}
