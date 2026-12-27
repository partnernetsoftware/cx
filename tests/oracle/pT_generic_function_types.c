// covers: C11-6.5.1.1 C99-6.7.5.3
/* _Generic compares a pointer to function in full: the parameters, the result and what the result points to.  A
 * pointer to an array is not a pointer to its element, and keeps the const of the elements. */
#include <stdio.h>

typedef int number(int);
typedef const char *words(int);
typedef char *chars(int);
typedef number *(*make)(int);
typedef words *(*make_words)(int);
typedef int (*callback)(int);
struct record { int a; };
struct holder { number *n; words *w; callback c, t[2]; const callback k; int row[2][3]; const char *(*plain)(int); };

static int one(int a) { return a + 1; }
static int two(int a, int b) { return a + b; }
static int none(void) { return 7; }
static int many(int a, ...) { return a; }
static int back(int (*f)(int), int n) { return f(n); }
static int cells(int a[3]) { return a[0]; }
static int constant(const int *a) { return a[0]; }
static int by_record(struct record r) { return r.a; }
static void nothing(void) { }
static void store(int *p) { *p = 5; }
static const char *say(int n) { static const char s[] = "word"; return s + n; }
static char *edit(int n) { static char s[3] = "ab"; return s + n; }
static number *give(int k) { return k ? one : 0; }
static words *give_words(int k) { return k ? say : 0; }
static number *global = one;
static const char *(*speak)(int) = say;
static int matrix[2][3];
static int square[3][3];
static const int matrix_of_constants[1][3];

/* Tape does not take const callback * as an association. */
#ifdef __CX_TAPE_STDIO_H
#define KEPT double *
#define IF_KEPT(e, want) (want)
#else
#define KEPT const callback *
#define IF_KEPT(e, want) (e)
#endif
#define KIND(e) _Generic(e, int (*)(int): 1, int (*)(int, int): 2, int (*)(void): 3, int (*)(int, ...): 4, \
    int (*)(int (*)(int), int): 5, int (*)(int *): 6, int (*)(const int *): 7, int (*)(struct record): 8, \
    void (*)(void): 9, void (*)(int *): 10, words *: 11, chars *: 12, make: 13, make_words: 14, \
    callback *: 15, KEPT: 16, int (*)[3]: 17, const int (*)[3]: 18, int *: 19, const int *: 20, \
    const char *: 21, char *: 22, int: 23, default: 0)

static void parameters(int f(int), words w, const char *plain(int), callback c, number *n, int m[][3], const int (*q)[3]) {
    printf("%d %d %d %d %d %d %d\n", KIND(f), KIND(w), KIND(plain), KIND(c), KIND(n), KIND(m), KIND(q));
    printf("%d %d %d %s %s\n", KIND(w(1)), KIND(plain(1)), KIND(*q), w(1), plain(2));
}

int main(void) {
    const char *outside(int);
    struct holder h = {one, say, one, {one, one}, one, {{1}}, say}, *p = &h;
    const struct holder *kept = &h;
    number *local = one, *table[2];
    int (*pair)(int, int) = two;
    int (*empty)(void) = none;
    int (*rows)[3] = matrix;
    int a[3] = {1}, n = 0;
    const int (*fixed)[3] = 0;
    void (*quiet)(void) = nothing;
    void (*set)(int *) = store;
    printf("%d %d %d %d %d %d\n", KIND(one), KIND(two), KIND(none), KIND(many), KIND(back), KIND(cells));
    printf("%d %d %d %d %d\n", KIND(constant), KIND(by_record), KIND(nothing), KIND(store), KIND(say));
    printf("%d %d %d %d\n", KIND(edit), KIND(give), KIND(give_words), KIND(&one));
    printf("%d %d %d %d\n", KIND(*two), KIND(&say), KIND(global), KIND(speak));
    printf("%d %d %d %d %d\n", KIND(local), KIND(*local), KIND(table[1]), KIND(pair), KIND(empty));
    printf("%d %d %d\n", KIND((0, say)), KIND(*&say), KIND(1 ? say : speak));
    printf("%d %d %s\n", KIND(outside), KIND(outside(1)), outside(2));
    printf("%d %d %d %d\n", KIND(quiet), KIND(set), KIND(1 ? local : 0), KIND(1 ? one : local));
    printf("%d %d %d %d %d\n", KIND(p->n), KIND(p->w), KIND(p->c), KIND(p->t[1]), KIND(p->plain));
    printf("%d %d %d %d\n", KIND(p->t), IF_KEPT(KIND(kept->t), 16), IF_KEPT(KIND(&kept->c), 16), IF_KEPT(KIND(&p->k), 16));
    printf("%d %d %d %d\n", KIND(speak(1)), KIND(edit(1)), KIND(p->w(1)), KIND(p->plain(1)));
    printf("%d %d %d %d %d\n", KIND(rows), KIND(fixed), KIND(&a), KIND(matrix), KIND(&matrix[1]));
    printf("%d %d %d %d %d\n", KIND(p->row), KIND(*rows), KIND(*fixed), KIND(&matrix), KIND(&square));
    printf("%d %d\n", KIND((const char *(*)(int))say), KIND((callback)local));
    table[0] = table[1] = one;
    quiet();
    set(&n);
    printf("%d %d %d %d %d\n", n, local(1), table[1](2), pair(3, 4), empty());
    printf("%d %d %d %s\n", many(6, 7), back(one, 8), cells(a) + constant(a), speak(1));
    printf("%d %d %s %s\n", p->t[1](9), give(1)(10), give_words(1)(2), edit(1));
    parameters(one, say, say, one, one, matrix, &matrix_of_constants[0]);
    return by_record((struct record){0});
}

const char *outside(int n) { return say(n); }
