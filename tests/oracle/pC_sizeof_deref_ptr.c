#include <time.h>

int printf(const char *, ...);

struct Pair { int lanes[4]; };
union Value { double scalar; int lanes[5]; };
typedef struct Pair Pair;
typedef int Row[5];
struct Refs { Pair *pair; union Value *value; int *integer; };
typedef Pair *PairPtr;

Pair *global_pair;
union Value *global_union;
int *global_int;
char *global_char;
double *global_double;

static void params(Pair *p, Row *row, union Value *u, int *i, char *c, double *d) {
    printf("params:%zu:%zu:%zu:%zu:%zu:%zu\n",
           sizeof *p, sizeof(*row), sizeof *u, sizeof(*i), sizeof *c, sizeof(*d));
}

static void members(void) {
    struct Refs refs = {0, 0, 0};
    struct Refs *ref = &refs;
    printf("member:%zu:%zu:%zu\n", sizeof(*refs.pair), sizeof *ref->value, sizeof(*ref->integer));
}

int main(void) {
    Pair *p = 0;
    PairPtr alias = 0;
    int (*array)[7] = 0;
    union Value *u = 0;
    int *i = 0;
    char *c = 0;
    double *d = 0;
    Pair **pp = &p;
    struct tm *calendar = 0;

    enum { PTR_DEREF_CONST = sizeof(*p) };
    printf("local:%zu:%zu:%zu:%zu:%zu:%zu:%zu:%zu\n", sizeof(*p), sizeof *p,
           sizeof(*alias), sizeof(*array), sizeof(*u), sizeof *i, sizeof(*c), sizeof *d);
    printf("global:%zu:%zu:%zu:%zu:%zu\n", sizeof(*global_pair), sizeof *global_union,
           sizeof(*global_int), sizeof *global_char, sizeof(*global_double));
    members();
    printf("nested:%zu:%zu:%zu const:%d\n",
           sizeof **pp, sizeof(*((Pair *)0)), sizeof(*(p + 0)), PTR_DEREF_CONST);
    printf("builtin-tm:%d:%d\n",
           sizeof(*calendar) == sizeof(struct tm), sizeof *calendar == sizeof(struct tm));
    params(0, 0, 0, 0, 0, 0);
    return 0;
}
