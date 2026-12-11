// covers: C99-6.5.16 C99-6.5.6
#include <stddef.h>
#include <stdio.h>

struct Record { int a, b, c; };
struct Cursors { char *c; int *i; long *l; struct Record *r; };
static char *gc;
static int *gi;
static long *gl;
static struct Record *gr;
static int calls;

static ptrdiff_t take(ptrdiff_t value) { ++calls; return value; }
static struct Cursors *select_cursor(struct Cursors *p) { ++calls; return p; }

#define CHECK(T, P, B) do {                              \
    T *end = (P += take(4));                             \
    int forward = end == B + 4 && P == B + 4;           \
    T *inside = (P -= take(3));                          \
    int back = inside == B + 1 && P == B + 1;            \
    T *start = (P += take(-1));                          \
    int negative = start == B && P == B;                \
    score = score * 10 + (forward && back && negative); \
} while (0)

static int parameters(char *c, int *i, long *l, struct Record *r) {
    char *bc = c;
    int *bi = i;
    long *bl = l;
    struct Record *br = r;
    int score = 0;
    CHECK(char, c, bc);
    CHECK(int, i, bi);
    CHECK(long, l, bl);
    CHECK(struct Record, r, br);
    return score;
}

int main(void) {
    char c[4];
    int i[4];
    long l[4];
    struct Record r[4];
    char *pc = c;
    int *pi = i;
    long *pl = l;
    struct Record *pr = r;
    int score = 0;
    CHECK(char, pc, c);
    CHECK(int, pi, i);
    CHECK(long, pl, l);
    CHECK(struct Record, pr, r);
    int locals = score;
    int params = parameters(c, i, l, r);

    gc = c; gi = i; gl = l; gr = r;
    score = 0;
    CHECK(char, gc, c);
    CHECK(int, gi, i);
    CHECK(long, gl, l);
    CHECK(struct Record, gr, r);
    int globals = score;

    struct Cursors m = {c, i, l, r};
    struct Cursors *p = &m;
    score = 0;
    CHECK(char, p->c, c);
    CHECK(int, p->i, i);
    CHECK(long, p->l, l);
    CHECK(struct Record, p->r, r);
    int members = score;

    int *end = (select_cursor(&m)->i += take(4));
    int forwards = end == i + 4 && m.i == i + 4;
    int *start = (select_cursor(&m)->i -= take(4));
    printf("%d %d %d %d %d %d %d\n", locals, params, globals, members,
           forwards, start == i && m.i == i, calls);
    return 0;
}
