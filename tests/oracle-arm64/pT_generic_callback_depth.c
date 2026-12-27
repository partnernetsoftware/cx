/* A pointer to a function pointer and a function that returns one more pointer are different types, in an association,
 * behind & * [] ?: and in the parameters of a callback; * on a function pointer gives the function. */
#include <stdio.h>
#define SHOW(e) printf("%s %d%d%d%d%d\n", #e, IS(e, const char *(*)(int)), IS(e, const char *(**)(int)), IS(e, const char **(*)(int)), \
    IS(e, const char *(*)(void)), IS(e, const char *(***)(int)))
#define IS(e, T) _Generic((e), T: 1, default: 0)

static const char *text = "text";
static const char *name(int n) { return text + n; }
static const char **place(int n) { (void)n; return &text; }
static int through(const char *(**p)(int)) { return (*p)(1)[0]; }
static int direct(const char **(*p)(int)) { return (*p)(0)[0][2]; }
struct ops { const char *(*one)(int); const char *(**many)(int); const char **(*where)(int); };
typedef const char *Name(int);
typedef const char **Place(int);

static const char *(*table[2])(int) = { name, name };

int main(void) {
    const char *(*fn)(int) = name, *(**pp)(int) = &fn, *(***ppp)(int) = &pp;
    const char **(*fp)(int) = place;
    Name *tn = name, **tp = &tn;
    Place *tq = place;
    struct ops o = { name, table, place };
    SHOW(fn); SHOW(pp); SHOW(ppp); SHOW(fp); SHOW(*fn); SHOW(*pp); SHOW(**pp); SHOW(*ppp); SHOW(**ppp); SHOW(*fp); SHOW(**fp);
    SHOW(&fn); SHOW(&pp); SHOW(name); SHOW(&name); SHOW(place); SHOW(*place); SHOW(tn); SHOW(tp); SHOW(*tp); SHOW(tq); SHOW(*tq);
    SHOW(table); SHOW(table[1]); SHOW(*table); SHOW(&table[1]); SHOW(o.one); SHOW(o.many); SHOW(o.where); SHOW(*o.many); SHOW(o.many[1]);
    SHOW(1 ? fn : 0); SHOW(1 ? 0 : pp); SHOW(1 ? *pp : fn); SHOW(((void)0, pp)); SHOW((const char *(**)(int))0); SHOW((const char **(*)(int))0);
    int (*t)(const char *(**)(int)) = through, (*d)(const char **(*)(int)) = direct;
    printf("parameters %d%d%d%d\n", IS(t, int (*)(const char *(**)(int))), IS(t, int (*)(const char **(*)(int))),
           IS(d, int (*)(const char *(**)(int))), IS(d, int (*)(const char **(*)(int))));
    printf("calls %c%c %d %d\n", (*pp)(0)[0], (***ppp)(3)[0], t(pp), d(fp));
    printf("%c%c%c\n", (*fp)(0)[0][1], (**fp)(0)[0][0], (*o.where)(0)[0][3]);
    return 0;
}
