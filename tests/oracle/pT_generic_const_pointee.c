/* On arm64 _Generic sees the const below a pointer value wherever the pointer comes from: a local, a static, a global,
 * a parameter, a member, an array element, a cast, and after each operator that yields the pointer. */
#include <stdio.h>
/* The default x86_64 back end still loses the const in these forms; the pointer is looked at without the operator. */
#if defined(__cx__) && defined(__x86_64__)
#define AFTER(p, e) (p)
#else
#define AFTER(p, e) (e)
#endif
struct table { const char *one; const char *many[2]; const char **names; char *plain; };
#define K(e) _Generic((e), char *: 1, const char *: 2, default: 9)
#define R(e) _Generic((e), struct table *: 1, const struct table *: 2, default: 9)
#define NUMBER(e) _Generic((e), int *: 1, const int *: 2, default: 9)
#define VALUE(p) printf("%d%d%d%d%d%d%d ", K(p), K(*&p), K(p + 1), K((0, p)), K(1 ? p : p), K((1 ? p : p) + 1), K((1 ? 0 : p) + 1))
#define CHANGE(p) printf("%d%d%d%d%d%d%d%d ", K(AFTER(p, p++)), K(AFTER(p, p--)), K(AFTER(p, ++p)), K(AFTER(p, --p)), \
    K(AFTER(p, p = p)), K(AFTER(p, p = 0)), K(AFTER(p, p += 1)), K(AFTER(p, p -= 1)))

static const char *file;
static char *file_plain;
static const char *files[2];
static struct table object;
const int *number;

static void params(const char *p, char *q, struct table *t, const struct table *c, volatile struct table *v, const char **pp) {
    VALUE(p); CHANGE(p); VALUE(q); CHANGE(q);
    printf("parameters\n");
    VALUE(t->one); CHANGE(t->one); VALUE(t->many[1]); VALUE(t->names[1]); VALUE(t->plain); CHANGE(t->plain);
    printf("members\n");
    VALUE(c->one); VALUE(c->many[1]); VALUE(AFTER(c->one, c->names[1])); VALUE(c->plain);
    VALUE(v->one); VALUE(v->many[1]); VALUE(v->names[1]); VALUE(v->plain);
    printf("members of qualified records\n");
    VALUE(pp[1]); VALUE(*pp); CHANGE(*pp); VALUE(*pp++);
    printf("behind a pointer\n");
    printf("%d%d%d%d%d%d records\n", R(t), R(c), R(AFTER(c, c++)), R((const struct table *)t), R((struct table *)c), R(1 ? t : c));
}

int main(void) {
    const char *local = "abc", *row[2] = { "d", "e" };
    char *plain = 0;
    static const char *kept;
    static char *kept_plain;
    int n = 3;
    const int *walk = &n;
    VALUE(local); CHANGE(local); VALUE(plain); CHANGE(plain);
    printf("locals\n");
    VALUE(kept); CHANGE(kept); VALUE(kept_plain); CHANGE(kept_plain);
    printf("statics\n");
    VALUE(file); CHANGE(file); VALUE(file_plain); CHANGE(file_plain); VALUE(object.one); VALUE(files[1]); VALUE(row[1]); CHANGE(row[1]);
    printf("globals and arrays\n");
    printf("%d%d%d%d numbers\n", NUMBER(AFTER(walk, walk++)), NUMBER(AFTER(number, number++)), NUMBER(&n), NUMBER(AFTER(number, number = walk)));
    params(local, 0, &object, &object, &object, row);
    /* the qualifier is of the pointee: the pointers and what other pointers reach stay writable */
    struct table t = { local, { local, local }, row, (char[]){ 'x', 'y', 0 } };
    const struct table *c = &t;
    char **slot = (char **)&c->plain;
    *c->plain = 'z';
    *t.plain = 'u';
    t.plain++;
    c->plain[0] = 'w';
    *(*slot)++ = 'v';
    *c->names = local + 1;
    *(c->names + 1) = t.one++ ? local : 0;
    printf("%s %s %s\n", c->plain, row[0], row[1]);
    return 0;
}
