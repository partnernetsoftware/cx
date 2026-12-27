int printf(const char *, ...);

#define K(e) _Generic(e, signed char: 1, char: 2, long long: 3, long: 4, int: 5, default: 0)
#define P(e) _Generic(e, const char *: 1, char *: 2, const int *: 3, int *: 4, long long *: 5, long *: 6, \
                      const signed char *: 7, signed char *: 8, default: 0)

typedef signed char tiny;
signed char row[2], one;
struct { signed char a; char b; const int *p; } s;
tiny named;
const char *text;
const int *place;
long long *wide;

int main(void) {
    signed char own = 0, mine[2] = { 0 }, *at = row;
    static signed char kept;
    const char *l = 0, *many[2] = { 0 }, **pp = &text;
    const int *li = 0;
    static const char *st;
    long long *lw = 0;
    int i = 0;
    printf("%d %d %d %d %d %d %d\n", K(row[0]), K(s.a), K(s.b), K(*at), K(mine[i]), K(named), K(kept));
    printf("%d %d %d %d %d %d\n", K(own = 1), K(one = 1), K(s.a = 1), K(*at = 1), K(row[i] = 1), K(own += 1));
    printf("%d %d %d %d %d\n", K(own++), K(--one), K(s.a++), K((*at)--), K(++row[1]));
    printf("%d %d %d %d %d\n", P(text = 0), P(place = 0), P(s.p = 0), P(l = 0), P(li = 0));
    printf("%d %d %d %d %d %d\n", P(text++), P(++text), P(place--), P(--place), P(wide++), P(++wide));
    printf("%d %d %d %d %d %d\n", P(l++), P(++l), P(li--), P(--li), P(lw++), P(--lw));
    printf("%d %d %d %d %d\n", P(st++), P(--st), P((*pp)++), P(many[i] = 0), P(s.p++));
    return 0;
}
