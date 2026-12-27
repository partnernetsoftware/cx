// covers: C99-6.7.5.1
/* The const of T (*const p)(int) belongs to the pointer: &p is a pointer to a const object, and typeof keeps it. */
#include <stdio.h>

typedef int (*callback)(int);
typedef const char *(*reader)(int);

static int twice(int x) { return 2 * x; }
static int next(int x) { return x + 1; }
static const char *word(int x) { return x ? "one" : "zero"; }

static int (*const fixed)(int) = twice;
const callback table[2] = {twice, next};
static int (*plain)(int) = next;
static const char *(*const text)(int) = word;

/* The const of a returned value: the same type is the same type, however it is spelled. */
typedef const int number(int);
typedef const int (*numbers)(int);
static const int (*spelled)(int);
static number *named;
static numbers pointer;

#define NUMBER(p) _Generic(p, const int (*)(int): 1, default: 0)
#define KIND(p) _Generic(p, callback *: 1, const callback *: 2, reader *: 3, const reader *: 4, default: 5)

static int parameters(int (*const a)(int), const char *(*const b)(int), int (*c)(int)) {
    __typeof__(b) *m = &b;
    printf("%d %d %d %d %s\n", KIND(&a), KIND(&b), KIND(&c), KIND(m), (*m)(1));
    return a(4) + c(4);
}

int main(void) {
    int (*const local)(int) = next;
    static int (*const lasting)(int) = twice;
    int (*const row[2])(int) = {next, twice};
    int (*open)(int) = twice;
    __typeof__(fixed) *m = &fixed;
    __typeof__(local) n = twice, *o = &n;

    printf("%d %d %d %d\n", KIND(&fixed), KIND(&table[1]), KIND(&plain), KIND(&text));
    printf("%d %d %d %d\n", KIND(&local), KIND(&lasting), KIND(&row[1]), KIND(&open));
    printf("%d %d %d %d\n", KIND(m), KIND(o), (*m)(3), (*o)(5));
    printf("%d %d %d %d %d %d %s\n", fixed(1), table[1](2), local(3), lasting(4), row[1](5), open(6), text(0));
    printf("%d %d %d\n", NUMBER(spelled), NUMBER(named), NUMBER(pointer));
    open = next;
    plain = open;
    printf("%d %d\n", plain(7), parameters(twice, word, next));
    return 0;
}
