/* A function pointer type has one identity for all its spellings, with signed char and long long told apart. */
int printf(const char *, ...);

#define KIND(x) _Generic((x), char (*)(int): 1, signed char (*)(int): 2, long (*)(int): 3, long long (*)(int): 4, default: 5)
#define NAMES(T, F, P, Q, D) typedef T F(int); typedef F *P; typedef P Q; typedef T (*D)(int); \
    P P##_file; D D##_file; \
    static void F##_show(F *star, P name) { \
        P a = 0; Q b = 0; D c = 0; F *d = 0; \
        printf("%d %d %d %d %d %d %d %d\n", KIND(star), KIND(name), KIND(a), KIND(b), KIND(c), KIND(d), KIND(P##_file), KIND(D##_file)); \
        printf("%d %d %d\n", _Generic(a, F *: 1, default: 0), _Generic(d, D: 1, default: 0), _Generic(P##_file, D: 1, default: 0)); \
    }

NAMES(char, C, CP, CQ, CD)
NAMES(signed char, S, SP, SQ, SD)
NAMES(long, L, LP, LQ, LD)
NAMES(long long, W, WP, WQ, WD)

/* const belongs to the variable, or to what the result points to. */
#define TEXT(x) _Generic((x), char *(*)(int): 1, const char *(*)(int): 2, default: 3)
#define NAMED(x) _Generic((x), Text *: 1, default: 2), _Generic((x), Line: 1, default: 2)
typedef const char *Text(int);
typedef const char *(*Line)(int);
typedef char *(*Edit)(int);
const char *(*text_file)(int);
char *(*edit_file)(int);
struct texts { const char *(*text)(int); signed char (*small)(int); };

static void texts(Text *const star, const char *(*direct)(int), Edit const edit, signed char (*const small)(int)) {
    const Line line = 0;
    char *(*const own)(int) = 0;
    long long (*wide)(int) = 0;
    static const char *(*kept)(int);
    struct texts s = {0, 0};
    printf("%d %d %d %d %d\n", TEXT(star), TEXT(direct), TEXT(edit), TEXT(line), TEXT(own));
    printf("%d %d %d %d\n", TEXT(text_file), TEXT(edit_file), TEXT(kept), TEXT(s.text));
    printf("%d %d %d\n", KIND(small), KIND(wide), KIND(s.small));
    printf("%d %d %d %d %d %d\n", NAMED(star), NAMED(line), NAMED(text_file));
}

#define TABLE(x) _Generic((x), const LP *: 1, LP *: 2, default: 3)

static void tables(const LP *kept) {
    LP one = 0;
    const LP *own = &one;
    LP *plain = &one;
    printf("%d %d %d %d\n", TABLE(kept), TABLE(own), TABLE(plain), _Generic(own, L *const *: 1, L **: 2, default: 3));
}

int main(void) {
    texts(0, 0, 0, 0);
    tables(0);
    C_show(0, 0); S_show(0, 0); L_show(0, 0); W_show(0, 0);
    return 0;
}
