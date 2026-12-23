/* A record stored through a computed pointer: the whole record arrives, no element beside it changes, and every part of
 * the statement is evaluated once, or not at all in the branch that is not taken.  Every element starts differently. */
#include <stdio.h>
#include <string.h>

#define RECORD(N, TYPE, COUNT) \
typedef struct { TYPE m[COUNT]; } R##N; \
struct Holder##N { R##N *p; }; \
static R##N row##N[4], *global##N; \
static R##N value##N(int v) { R##N r; for (int j = 0; j < COUNT; j++) r.m[j] = (TYPE)(v + j % 13); return r; } \
static R##N *at##N(int i) { return global##N + i; } \
static void begin##N(void) { for (int i = 0; i < 4; i++) row##N[i] = value##N(20 + 25 * i); global##N = row##N; } \
static void end##N(const char *form) { \
    printf(#N " %s", form); \
    for (int i = 0; i < 4; i++) { \
        long long sum = 0; \
        for (int j = 0; j < COUNT; j++) sum = (sum * 3 + row##N[i].m[j]) % 1000003; \
        printf(" %d/%lld", (int)row##N[i].m[0], sum); \
    } \
    puts(""); \
    begin##N(); \
} \
static void run##N(void) { \
    R##N x = value##N(7), *pa = row##N, *pe = row##N + 3, *q = row##N, **pp = &pa, *table[2]; \
    struct Holder##N w, *pw = &w; \
    void *raw = row##N + 1; \
    int k = 1; \
    w.p = row##N; table[0] = row##N; table[1] = row##N + 1; \
    begin##N(); \
    *(pa + 1) = x; end##N("add"); \
    *(pa + k) = x; end##N("add variable"); \
    *(k + pa) = x; end##N("add reversed"); \
    *(pe - 1) = x; end##N("subtract"); \
    *(row##N + 1) = x; end##N("array add"); \
    *++pa = x; end##N("increment"); \
    *--pa = x; end##N("decrement"); \
    *(pa + 1) = *(pa + 3); end##N("from computed"); \
    *(pa + 1) = *(pa + 2) = x; end##N("chain"); \
    *(pa + 1) = value##N(9); end##N("from call"); \
    *(R##N *)((char *)pa + sizeof x) = x; end##N("cast"); \
    *(R##N *)raw = x; end##N("cast void"); \
    *(w.p + 1) = x; end##N("member add"); \
    *(pw->p + k) = x; end##N("arrow add"); \
    *(table[k] + 1) = x; end##N("table add"); \
    *(*pp + 1) = x; end##N("indirect add"); \
    *(global##N + 1) = x; end##N("global add"); \
    *at##N(2) = x; end##N("call"); \
    *&row##N[k] = x; end##N("address"); \
    *(&row##N[0] + k) = x; end##N("address add"); \
    *(k, pa) = x; end##N("comma"); \
    *(q = pa + 1) = x; end##N("assignment"); \
    *(q += 1) = x; end##N("add assignment"); \
    *(k ? pa + 1 : pa) = x; end##N("conditional"); \
    *(pa + 1) = (R##N){{3}}; end##N("literal"); \
    k = (*(pa + 1) = x).m[0] == 7; end##N(k ? "used" : "used wrongly"); \
    *pa = x; end##N("plain"); \
    *pa++ = x; pa--; end##N("increment after"); \
    pa[k] = x; end##N("subscript"); \
    **pp = x; end##N("indirect"); \
    (*(pa + 1)) = x; end##N("parentheses"); \
}
RECORD(1, signed char, 1) RECORD(3, signed char, 3) RECORD(4, int, 1) RECORD(7, signed char, 7) RECORD(8, int, 2)
RECORD(12, int, 3) RECORD(24, long long, 3) RECORD(33, signed char, 33) RECORD(1200, int, 300)

static int calls, others, values, indexes;
static R12 *once(int i) { calls++; return row12 + i; }
static R12 *other(int i) { others++; return row12 + i; }
static R12 fresh(int v) { values++; return value12(v); }
static int step(int i) { indexes++; return i; }
static void count(const char *form) {
    printf("calls %d %d values %d indexes %d: ", calls, others, values, indexes);
    calls = others = values = indexes = 0;
    end12(form);
}

int main(void) {
    run1(); run3(); run4(); run7(); run8(); run12(); run24(); run33(); run1200();
    R12 *p = row12, *q;
    int k = 1, yes = 1;
    begin12();
    *once(1) = fresh(5); count("call");
    *(once(1) + step(1)) = fresh(5); count("call add");
    *(p + step(2)) = *once(0); count("index");
    *(p + k++) = fresh(6); count("increment in the index");
    *(yes ? once(1) : other(2)) = fresh(5); count("first branch");
    *(!yes ? once(1) : other(2)) = fresh(5); count("second branch");
    *(p + 1) = yes ? fresh(4) : *other(3); count("value branch");
    *(q = once(3)) = fresh(5); count("assignment");
    *(step(1), once(2)) = fresh(5); count("comma");
    *once(1) = *other(2) = fresh(8); count("chain");
    if (!yes && (*once(1) = fresh(5)).m[0]) puts("unreachable");
    count("not evaluated");
    for (int i = 0; i < 3; i++) *(p + step(i)) = fresh(i);
    count("loop");
    printf("%d %d\n", k, (int)(q - row12));
    return 0;
}
