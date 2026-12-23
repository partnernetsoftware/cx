/* `static` may follow the type or a qualifier. The object keeps its value and its address. */
#include <stdio.h>

typedef int T;
typedef int *P;
typedef struct { int a, b; } R;
struct S { int a; char c[4]; };
enum E { E0, E1, E2 };

const static int file_const[2] = {1, 2};
int static file_count = 4;
int static file_step(void) { return ++file_count; }

static int q_volatile(void) { volatile static int n = 5; return n++; }
static int q_const(int i) { const static int t[3] = {7, 8, 9}; return t[i]; }
static const char *q_text(int i) { const static char s[] = "hello"; return s + i; }
static int after_int(void) { int static n; return ++n; }
static long after_long(void) { long static n = 1L << 33; return ++n; }
static unsigned between(void) { unsigned static int n = 3; return ++n; }
static int after_char(void) { char static n = 'a'; return ++n; }
static int after_short(void) { short static n; n += 2; return n; }
static int after_typedef(void) { T static n = 3; return ++n; }
static int after_enum(void) { enum E static n; int r = n; n = E2; return r; }
static int array(void) { volatile static int a[] = {5, 6}; return a[1]++; }
static int rows(void) { int static a[2][2] = {{1, 2}, {3, 4}}; return a[1][0]++; }
static int list(void) { int static a = 1, b = 10; a++; b += a; return b; }
static double fp(void) { volatile static double d = 1.5; d += 1; return d; }
static float fp4(void) { float static d = 0.5f; d += 1; return d; }
static int tag_record(void) { struct S static s = {3, "ab"}; return ++s.a + s.c[1]; }
static int const_tag(void) { volatile static struct S s = {5, "x"}; return s.a++; }
static int name_record(void) { R static r = {1, 2}; r.b += r.a; return r.b; }
static int body_record(void) { struct { int a; } static s = {6}; return ++s.a; }
static int const_body(void) { volatile static struct { int a; } s = {8}; return ++s.a; }
static int records(void) { R static r[2] = {{1, 2}, {3, 4}}; return ++r[1].a; }

static int pointer(void) {
    static int k;
    int static *p;
    int seen = p == &k;
    p = &k;
    return seen;
}

static int const_pointer(void) {
    static const int k = 1;
    const static int *p;
    int seen = p == &k;
    p = &k;
    return seen;
}

static int named_pointer(void) {
    static int k;
    P static p;
    int seen = p == &k;
    p = &k;
    return seen;
}

static int record_pointer(void) {
    static R k;
    R static *p;
    int seen = p == &k;
    p = &k;
    return seen;
}

/* An automatic object after a late static one stays automatic. */
static int automatic(void) {
    const static int k = 2;
    int n = 1;
    n += k;
    const int m = n;
    return m;
}

static int looped(void) {
    int last = 0;
    for (int i = 0; i < 4; i++) {
        int static n = 10;
        last = n++;
    }
    return last;
}

static int fill(int n) {
    volatile char b[256];
    for (int i = 0; i < 256; i++) b[i] = (char)n;
    return b[9];
}

int main(void) {
    const char *s = q_text(0);
    for (int i = 0; i < 3; i++) {
        int v = fill(65 + i);
        printf("%d %d %d %d", v, q_volatile(), q_const(i), after_int());
        printf(" %d %u %d %d", (int)(after_long() - (1L << 33)), between(), after_char(), after_short());
        printf(" %d %d %d %d %d", after_typedef(), after_enum(), array(), rows(), list());
        printf(" %.2f %.2f\n", fp(), (double)fp4());
        printf("%d %d %d", tag_record(), const_tag(), name_record());
        printf(" %d %d %d", body_record(), const_body(), records());
        printf(" %d %d %d %d", pointer(), const_pointer(), named_pointer(), record_pointer());
        printf(" %d %d %d\n", automatic(), looped(), file_step() + file_const[1]);
    }
    printf("%s %s\n", s, q_text(2));
    return 0;
}
