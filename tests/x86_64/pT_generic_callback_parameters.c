#include <stdio.h>
/* C99 6.7.5.3p15: _Generic compares the parameters of a pointer to a function, whatever their types are. */
typedef struct first { int number; } first;
typedef struct second { int number; } second;
typedef union either { int number; char letter; } either;
typedef enum color { RED, GREEN } color;
typedef enum { UP, DOWN } move;
typedef int of_first(first *);
typedef int of_second(second *);
typedef of_first *to_first;
typedef to_first also_first;
typedef of_second *to_second;
typedef int (*of_const)(const first *);
typedef int (*by_value)(first);
typedef int (*of_either)(either *);
typedef int (*of_color)(color);
typedef int (*of_move)(move);
typedef int (*of_callback)(to_first, first *);
typedef int (*of_other)(to_second, first *);
typedef void (*of_nothing)(void);
typedef struct { int pad; to_first call; to_first list[2]; } holder;

#define KIND(e) _Generic(e, to_second: 1, to_first: 2, to_second *: 3, to_first *: 4, by_value: 5, by_value *: 6, \
    of_either: 7, of_either *: 8, of_color: 9, of_move: 10, of_callback: 11, of_other: 12, of_callback *: 13, \
    of_other *: 14, of_const: 15, of_const *: 16, default: 99)
#define IS(e, type) _Generic(e, type: "yes", default: "no")

static int read_first(struct first *r) { return r->number; }
static int read_const(const first *r) { return r->number + 1; }
static int read_value(first r) { return r.number + 2; }
static int read_either(either *r) { return r->number + 3; }
static int read_color(color c) { return (int)c + 4; }
static int read_move(move m) { return (int)m + 5; }
static int read_through(to_first f, first *r) { return f(r) + 6; }
static int read_second(second *r) { return r->number + 7; }
to_first in_file = read_first;
extern const to_first fixed[2];

static int parameter(of_first p, to_second q) { return KIND(p) * 1000 + KIND(&p) * 100 + KIND(q) * 10 + KIND(&q); }

int main(void) {
    also_first p = read_first, *at = &p, list[2] = {read_first, read_first};
    static to_second kept = read_second;
    of_const k = read_const;
    by_value v = read_value;
    of_either u = read_either;
    of_color c = read_color;
    of_move m = read_move;
    of_callback f = read_through;
    void (*nothing)(void) = 0;
    int (*spelled)(first *) = read_first;
    holder h = {0, read_first, {read_first, read_first}}, *to = &h;
    first one = {5};
    second two = {6};
    either any = {7};

    puts(IS(&p, to_first *));
    puts(IS(&p, to_second *));
    puts(IS(p, int (*)(struct first *)));
    puts(IS(p, int (*)(const first *)));
    printf("%d %d %d %d\n", KIND(p), KIND(&p), KIND(at), KIND(*at));
    printf("%d %d %d %d\n", KIND(list), KIND(list[1]), KIND(&list[1]), KIND(*list));
    printf("%d %d %d %d\n", KIND(kept), KIND(&kept), KIND(k), KIND(&k));
    printf("%d %d %d %d\n", KIND(v), KIND(&v), KIND(u), KIND(&u));
    printf("%d %d %d %d\n", KIND(c), KIND(m), KIND(f), KIND(&f));
    printf("%d %d %d\n", KIND(spelled), KIND(&spelled), KIND(read_first));
    printf("%d %d %d %d %d\n", KIND(h.call), KIND(&h.call), KIND(to->call), KIND(&to->call), KIND(to->list[1]));
    printf("%d %d %d\n", KIND(in_file), KIND(&in_file), KIND((to_second)0) + (in_file != read_first));
    printf("%d\n", _Generic(fixed, const to_first *: 1, to_first *: 2, default: 3));
    printf("%s %s\n", IS(nothing, of_nothing), IS(&nothing, of_nothing *));
    {
        extern const to_first fixed[2];
        printf("%d %d\n", _Generic(fixed, const to_first *: 1, to_first *: 2, default: 3),
               _Generic(&fixed[0], const to_first *: 1, to_first *: 2, default: 3));
    }
    printf("%d %d %d %d %d %d %d\n", p(&one), k(&one), v(one), u(&any), c(GREEN), m(DOWN), f(p, &one));
    printf("%d %d %d\n", kept(&two), fixed[1](&one), parameter(p, kept));
    return 0;
}

const to_first fixed[2] = {read_first, read_first};
