/* The value of the operand has the type of _Generic: its own qualifiers are gone, an array is a pointer, and const and
 * volatile below the first star count, each at its level. */
int printf(const char *, ...);
struct record { int a; const int b; int *const c; const int *d; int row[2]; };
typedef const int fixed;
typedef const int *view;
static const int numbers[2] = {1, 2};
static const int *views[2];
static const char *name(void) { return "a"; }

#define KIND(x) _Generic((x), int: 1, const int *: 2, int *: 3, int *const *: 4, int **: 5, const int **: 6, \
    volatile int *: 7, const volatile int *: 8, default: 0)
#define TEXT(x) _Generic((x), char *: 1, const char *: 2, signed char *: 3, unsigned char *: 4, default: 0)
#define RECORD(x) _Generic((x), struct record *: 1, const struct record *: 2, struct record: 3, default: 0)

int main(void) {
    int n = 1, i = 1, plain[2] = {1, 2};
    const int value = 1, row[2] = {1, 2};
    const int *p = &n;
    int *const q = &n;
    int **pp = 0;
    volatile int changing = 1;
    const volatile int both = 1;
    fixed alias = 1;
    view seen = &n;
    char text[2] = "a";
    const char *constant = text;
    signed char small = 1;
    unsigned char byte = 1;
    const long long wide = 1;
    const long middle = 1;
    struct record r = {1, 2, 0, 0, {3, 4}}, *s = &r;
    const struct record k = {1, 2, 0, 0, {3, 4}}, *t = &k;
    void *none[2] = {0, 0};
    __typeof__(p) same = p;
    __typeof__(*p) *star = p;

    printf("value %d %d %d %d %d\n", KIND(value), KIND(row[i]), KIND(numbers[i]), KIND(alias), KIND(both));
    printf("array %d %d %d %d\n", KIND(plain), KIND(row), KIND(numbers), KIND(views));
    printf("address %d %d %d %d %d\n", KIND(&n), KIND(&value), KIND(&row[i]), KIND(&changing), KIND(&both));
    printf("pointer %d %d %d %d %d %d\n", KIND(p), KIND(q), KIND(&p), KIND(&q), KIND(pp), KIND(seen));
    printf("step %d %d %d %d %d\n", KIND(p + i), KIND(i ? p : 0), KIND(i ? p : &n), KIND(&*p), KIND(views[i]));
    printf("member %d %d %d %d %d\n", KIND(&r.a), KIND(&r.b), KIND(&r.c), KIND(r.c), KIND(r.d));
    printf("const record %d %d %d %d %d\n", KIND(&k.a), KIND(k.a), KIND(k.row), KIND(&t->a), KIND(s->row));
    printf("record %d %d %d %d %d %d\n", RECORD(&r), RECORD(&k), RECORD(s), RECORD(t), RECORD(t + i), RECORD(*t));
    printf("text %d %d %d %d %d %d\n", TEXT(text), TEXT(constant), TEXT("ab"), TEXT(name()), TEXT(&small), TEXT(&byte));
    printf("long %d %d\n", _Generic(wide, long: 1, long long: 2, default: 0), _Generic(middle, long: 1, long long: 2, default: 0));
    printf("void %d %d\n", _Generic(none[i], void *: 1, void **: 2, default: 0), _Generic(none, void *: 1, void **: 2, default: 0));
    printf("typeof %d %d\n", KIND(same), KIND(star));
    return 0;
}
