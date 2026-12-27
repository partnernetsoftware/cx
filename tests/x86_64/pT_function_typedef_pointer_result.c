/* The stars of a function typedef are those of its result: F *f is one pointer to int *(int *). */
int printf(const char *, ...);

typedef int *Next(int *);
typedef Next *Step;
typedef Next **Table;
typedef void *Raw(void *);

static int cells[4] = {1, 2, 3, 4};
Next next;
Next *global;
Next *globals[2];
struct item { Next *step; int count; Next **table; } item;

int *next(int *p) { return p + 1; }
static void *raw(void *p) { return (char *)p + sizeof(int); }
static Next *pick(Next *x, Next **y) { return y ? *y : x; }
static int star(Next *x) { return *x(cells) + _Generic(x, Step: 10, default: 20); }
static int plain(Next x) { return *x(cells) + _Generic(x, Next *: 10, default: 20); }

int main(void) {
    typedef int *Inner(int *);
    Next *local = next, *row[2] = {next, next};
    Inner *inner = next;
    struct { Inner *step; int count; } held = {next, 7};
    typedef Inner **Inners;
    Inners walk = &inner;
    Raw *bytes = raw;
    Table table = &local;
    void *address = (void *)next;
    global = next; globals[1] = next; item.step = next; item.table = &local;
    printf("%d %d %d %d %d\n", *global(cells), *globals[1](cells), *item.step(cells), *(*item.table)(cells), *local(cells));
    printf("%d %d %d %d\n", *row[1](cells), *((Next *)address)(cells), *pick(local, 0)(cells), *(*table)(cells));
    printf("%d %d %d %d\n", star(next), plain(next), *(int *)bytes(cells), *inner(cells));
    printf("%d %d %d\n", (int)sizeof item, (int)sizeof *local(cells), (int)sizeof globals);
    printf("%d %d %d %d\n", *held.step(cells), held.count, *(*walk)(cells), *((Inner *)address)(cells));
    return 0;
}
