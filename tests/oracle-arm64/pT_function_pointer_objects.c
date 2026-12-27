// covers: C99-6.5.2.2,C99-6.7.5.3
/* Tables of pointers to functions, rows of such tables, and typeof of a function: which star is that of the call. */
int printf(const char *, ...);
typedef int (*callback)(int);
static int next(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static int last;
static void put(int x) { last = x; }
static void put_next(int x) { last = x + 1; }
static void (*actions[2])(int) = {put, put_next};
static void (*grid[2][2])(int) = {{put, put_next}, {put_next, put}};
struct holder {
    int pad;
    void (*actions[2])(int);
    void (*single)(int);
};
static callback rows[2][2] = {{next, twice}, {twice, next}};
static int through_row(callback (*row)[2], int x) { return (*row)[1](x) + (*(*row)[1])(x) + (**row)(x) + row[1][0](x); }
static int typed(__typeof__(next) f, int x) {
    int before = f(x);
    f = twice;
    return before * 100 + f(x);
}
static __typeof__(next) *shared = twice;
int main(void) {
    struct holder h = {0, {put, put_next}, put}, *p = &h;
    actions[1](1);
    printf("%d ", last);
    (*actions[0])(5);
    printf("%d ", last);
    grid[1][0](6);
    printf("%d ", last);
    h.actions[1](7);
    printf("%d ", last);
    (*p->actions[0])(9);
    printf("%d %d %d %d\n", last, (int)sizeof actions, (int)sizeof grid, (int)sizeof h.actions);

    callback (*row)[2] = rows, local[2][2] = {{twice, next}, {next, next}};
    printf("%d %d %d %d\n", (**rows)(4), (**row)(4), (*row[1])(4), (**local)(4));
    printf("%d\n", through_row(rows, 10));

    __typeof__(next) *f = twice, **pf = &f, *table[2] = {next, twice};
    callback object = twice, const_seen = next;
    const callback *constant = &object;
    __typeof__(*object) *g = next;
    __typeof__(&next) *address = &const_seen;
    __typeof__(*constant) *kept = &object;
    printf("%d %d %d %d\n", f(4), (*f)(4), (*pf)(4), table[1](4));
    printf("%d %d %d %d\n", g(4), (*address)(4), (*kept)(4), shared(4));
    printf("%d %d\n", _Generic(next, callback: 1, default: 2), _Generic(*next, callback: 1, default: 2));
    printf("%d %d\n", typed(next, 4), ((__typeof__(next) *)(void *)next)(1));
    return 0;
}
