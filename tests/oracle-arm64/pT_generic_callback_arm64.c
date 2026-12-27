/* _Generic compares the parameters and the result of a pointer to function, however the operand is written: a member,
 * an element, *p, a local or static object without a typedef. All of them took the default association. */
int printf(const char *, ...);
struct point { int x, y; };
struct other { int x, y; };
typedef int (*Handler)(int);
typedef double (*Scale)(double);
typedef Handler *Table;
typedef const Handler Fixed;
typedef Handler const *Fixed_table;
struct context {
    Handler one, two[2];
    Handler *table;
    Scale scale;
    void (*done)(void);
    Fixed fixed;
    Fixed_table fixed_table;
};
static int next(int x) { return x + 1; }
static Handler handlers[2];
static Scale scales[2];
static Table table(void) { return handlers; }
static Fixed file_fixed = next;

#define LEVEL(x) _Generic((x), int (*)(int): 1, int (**)(int): 2, const Handler *: 3, Handler *const *: 4, default: 0)
#define KIND(x) _Generic((x), int (*)(int): 1, double (*)(double): 2, void (*)(void): 3, void (*)(int): 4, \
    int (**)(int): 5, double (**)(double): 6, void (*)(struct point *): 7, void (*)(struct other *): 8, \
    int (*)(Handler, int): 9, int (*)(struct point, int): 10, \
    int (*)(int (*)(double), int): 11, int (*)(int (*)(struct point *)): 12, default: 0)

int main(void) {
    struct context c, *p = &c;
    int i = 1;
    Handler h = next, row[2], *q = row;
    Scale *s = scales;
    int (*plain)(int) = next;
    void (*nothing)(void) = 0;
    void (*number)(int) = 0;
    static void (*kept)(int);
    void (*many[2])(int);
    void (*point)(struct point *) = 0;
    void (*named)(struct other *o) = 0;
    int (*nested)(Handler h, int) = 0;
    int (*value)(struct point, int) = 0;
    printf("member %d %d %d %d %d %d\n", KIND(c.one), KIND(p->one), KIND(p->two[i]), KIND(p->scale), KIND(p->done),
        KIND(p->table));
    printf("local %d %d %d %d %d\n", KIND(h), KIND(&h), KIND(row[i]), KIND(row), KIND(*h));
    printf("pointer %d %d %d %d\n", KIND(q), KIND(*q), KIND(&q[i]), KIND(q[i]));
    printf("file %d %d %d %d %d\n", KIND(handlers), KIND(handlers[i]), KIND(scales[i]), KIND(s), KIND(*s));
    printf("call %d %d\n", KIND(table()), KIND(table()[i]));
    printf("plain %d %d %d %d %d\n", KIND(plain), KIND(&plain), KIND(next), KIND(&next), KIND(i ? h : plain));
    printf("void %d %d %d %d\n", KIND(nothing), KIND(number), KIND(kept), KIND(many[i]));
    printf("parameters %d %d %d %d\n", KIND(point), KIND(named), KIND(nested), KIND(value));
    int (*spelled)(int (*callback)(int), int) = 0;
    int (*spelled_double)(int (*callback)(double), int) = 0;
    int (*spelled_record)(int (*compare)(struct point points[])) = 0;
    int (*constant)(const Handler callback, int) = 0;
    printf("names %d %d %d %d\n", KIND(spelled), KIND(spelled_double), KIND(spelled_record), KIND(constant));
    const Handler before = next;
    Handler const after = next, pair[2] = {next, next};
    Fixed alias = next;
    const Handler *to_const = &before;
    Handler *const const_table = handlers;
    typedef const Handler Block;
    Block block = next;
    struct context k = {.fixed = next};
    printf("const %d %d %d %d %d %d\n", LEVEL(before), LEVEL(after), LEVEL(pair[i]), LEVEL(alias), LEVEL(k.fixed), LEVEL(*to_const));
    printf("const pointer %d %d %d %d %d\n", LEVEL(&before), LEVEL(&after), LEVEL(pair), LEVEL(to_const), LEVEL(&const_table));
    printf("const alias %d %d %d %d %d\n", LEVEL(&alias), LEVEL(&k.fixed), LEVEL(k.fixed_table), LEVEL(&file_fixed), LEVEL(&block));
    printf("value %d %d %d\n", before(4) + alias(5), pair[i](6), block(7) + file_fixed(8));
    return 0;
}
