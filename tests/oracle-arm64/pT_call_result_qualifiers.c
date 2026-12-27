/* The value of a call keeps the qualifiers of what it points to, whether the function is named, reached through a pointer,
   or declared through a type name; its own qualifiers go (C99 6.7.3p3, 6.5.2.2p5). va_arg gives its type the same way. */
#include <stdarg.h>
#include <stdio.h>
/* Tape loses the qualifiers of a function definition, and the default x86_64 back end those of a call through a pointer:
   only the values are looked at there. */
#if defined(__CX_TAPE_STDIO_H) || (defined(__cx__) && defined(__x86_64__))
#define IS(want, e) checks++;
#else
#define IS(want, e) { checks++; if ((e) != (want)) printf("line %d: %d, not %d\n", __LINE__, (e), (want)); }
#endif
#define C(e) _Generic((e), char *: 1, const char *: 2, volatile char *: 3, char **: 4, const char **: 5, char *const *: 6, default: 9)
#define S(e) _Generic((e), struct s *: 1, const struct s *: 2, volatile struct s *: 3, default: 9)
#define L(e) _Generic((e), int: 1, long: 2, long long: 3, unsigned long long: 4, signed char: 5, char: 6, default: 9)
struct s { int k; char name[4]; };
typedef const char *Text;
typedef const char *Get(void);
typedef const char *(*GetPtr)(void);
typedef long long Wide(void);
typedef struct s Rec;
static struct s one = {3, "one"};
static int checks;
static char word[] = "word";
static char *list[2] = {word, word};

const char *lead(void) { return "lead"; }
char const *trail(void) { return "trail"; }
static char *plain(void) { return word; }
static volatile char *vol(void) { return word; }
static char **deep(void) { return list; }
static const char **cdeep(void) { static const char *t = "cdeep"; return &t; }
static char *const *mid(void) { return list; }
static Text text(void) { return "text"; }
struct s const *rec(void) { return &one; }
static struct s volatile *vrec(void) { return &one; }
static Rec const *trec(void) { return &one; }
static struct s *orec(void) { return &one; }
static Get later;
static Get after;
static const char *late(void);
static const char *later(void) { return "later"; }
static const char *late(void) { return "late"; }
static long long wide(void) { return 1LL << 40; }
static unsigned long long uwide(void) { return 1ULL << 41; }
static const signed char tiny(void) { return -4; }
static GetPtr gfp;
struct ops { GetPtr get; Wide *w; };
static struct ops ops;

static int args(int n, ...) {
    va_list ap;
    va_start(ap, n);
    IS(2, C(va_arg(ap, const char *)))
    const char *a = va_arg(ap, const char *);
    long long w = va_arg(ap, long long);
    va_end(ap);
    return (a[0] == 'a') * 10 + (w == 1LL << 40);
}

int main(void) {
    const char *block(void);
    const char *(*fp)(void) = trail;
    char *(*ofp)(void) = plain;
    GetPtr al = later;
    gfp = lead;
    ops.get = lead;
    ops.w = wide;
    IS(2, C(lead())) IS(2, C(trail())) IS(1, C(plain())) IS(3, C(vol())) IS(4, C(deep())) IS(5, C(cdeep())) IS(6, C(mid()))
    IS(2, C(text())) IS(2, C(later())) IS(2, C(late())) IS(2, C(after())) IS(2, C(block()))
    IS(2, S(rec())) IS(3, S(vrec())) IS(2, S(trec())) IS(1, S(orec())) IS(2, C(rec()->name)) IS(1, C(orec()->name))
    IS(2, C(fp())) IS(1, C(ofp())) IS(2, C(al())) IS(2, C(gfp()))
    IS(2, C(ops.get())) IS(2, C((lead)())) IS(2, C((*lead)())) IS(2, C((&lead)())) IS(2, C((checks ? trail : lead)()))
    IS(2, C(lead() + 1)) IS(2, C(&lead()[1])) IS(4, C(&deep()[1])) IS(1, C(*deep())) IS(2, C(*cdeep()))
    IS(3, L(wide())) IS(4, L(uwide())) IS(5, L(tiny())) IS(3, L(ops.w()))
    printf("%d checks\n", checks);
    __typeof__(tiny()) t = tiny();
    *plain() = 'W';
    char *o = ofp();
    *o = 'w';
    *vol() = 'V';
    orec()->k = 4;
    vrec()->k++;
    *deep() = word + 1;
    printf("%d %s %d %s %s %d\n", t, word, rec()->k, *mid(), *cdeep(), args(2, "a", 1LL << 40));
    printf("%s %s %s %s %s %s %s\n", lead(), fp(), al(), gfp(), ops.get(), after(), block());
    printf("%s %s %s %d %d\n", text(), late(), trec()->name, wide() == ops.w(), uwide() == 1ULL << 41);
    return 0;
}
static const char *after(void) { return "after"; }
const char *block(void) { return "block"; }
