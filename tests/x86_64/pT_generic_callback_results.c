/* A call through a pointer has the type of the result: signed char is not char, long long is not long, and a pointer
 * keeps the qualifiers of what it points to.  An element of a local table of callbacks has the callback's type. */
int printf(const char *, ...);

#define VALUE(x) _Generic((x), char: 1, signed char: 2, long: 3, long long: 4, char *: 5, const char *: 6, default: 7)

typedef signed char Small(int);
typedef long long Wide(int);
typedef const char *Text(int);
typedef long Plain(int);
struct calls { Small *small; long long (*wide)(int); Text *text; };

static signed char small(int i) { return (signed char)-i; }
static long long wide(int i) { return i * 5000000000LL; }
static const char *text(int i) { static const char letters[] = "abcdef"; return letters + i; }
static long plain(int i) { return i + 1; }
static char *edit(int i) { static char s[] = "xyz"; return s + i; }

Small *global = small;

int main(void) {
    Small *s = small, *table[2] = {small, small};
    long long (*w)(int) = wide;
    Text *t = text, *texts[2] = {text, text};
    char *(*e)(int) = edit;
    Plain *p = plain;
    struct calls c = {small, wide, text}, *at = &c;
    printf("%d %d %d %d %d\n", VALUE(s(1)), VALUE(w(1)), VALUE(t(1)), VALUE(e(1)), VALUE(p(1)));
    printf("%d %d %d %d\n", VALUE(global(1)), VALUE(table[1](1)), VALUE(texts[1](1)), VALUE((*s)(1)));
    printf("%d %d %d %d\n", VALUE(c.small(1)), VALUE(at->wide(1)), VALUE(at->text(1)), VALUE(t(1)[0]));
    printf("%d %d %d\n", VALUE(p(s(1))), VALUE(w(1) + p(1)), VALUE(s(1) + 0));
    printf("%d %d\n", _Generic(table[1], Small *: 1, default: 2), _Generic(texts[0], const char *(*)(int): 1, char *(*)(int): 2, default: 3));
    printf("%d %lld %s %s %ld\n", table[1](3), at->wide(2), texts[1](2), e(1), p(4));
    return 0;
}
