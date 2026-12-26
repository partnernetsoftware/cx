// covers: C99-6.5.3 C99-6.3.2.1
#include <stdio.h>

/* `*f` on a pointer to a function is the function again, also when the
   function returns a pointer; on a pointer to such a pointer it is a load. */
typedef int (*Op)(int, int);
struct Entry { const char *(*name)(int); Op op; };
static int row[3] = {5, 6, 7};
static int add(int a, int b) { return a + b; }
static int sub(int a, int b) { return a - b; }
static const char *word(int a) { return a ? "yes" : "no"; }
static int *cell(int a) { return row + a; }
static void *raw(int a) { return row + a; }
static double half(double a) { return a / 2; }
static const char *(*global_word)(int) = word;
static const char *through(const char *(*f)(int), int a) { return (*f)(a); }
static const char *plain(const char *f(int), int a) { return (*f)(a); }
static int count(int *(*f)(int)) { int n = 0; for (int i = 0; i < 3; i++) n += *(*f)(i); return n; }

int main(void) {
    const char *(*w)(int) = word;
    int *(*c)(int) = cell;
    void *(*r)(int) = raw;
    double (*h)(double) = half;
    Op op = sub;
    struct Entry e = {word, add};
    struct Entry *p = &e;
    printf("%s %s %s\n", (*w)(0), (**w)(1), (*global_word)(1));
    printf("%d %d\n", *(*c)(1), (*c)(0)[2]);
    printf("%d %.2f %d\n", *(int *)(*r)(2), (*h)(5.0), (*op)(7, 3));
    printf("%s %s %d\n", through(w, 1), plain(word, 0), count(cell));
    printf("%s %s %d\n", (*e.name)(1), (*p->name)(0), (*p->op)(7, 3));
    const char *(**pw)(int) = &w;
    int *(**pc)(int) = &c;
    printf("%s %s %d\n", (*pw)(1), (**pw)(0), *(*pc)(1));
    *pw = word;
    printf("%s\n", w(0));
    __typeof__(sub) *t = sub, *u = &add;
    __typeof__(*op) *v = op;
    __typeof__(word) *x = word;
    __typeof__(op) *y = &op;
    printf("%d %d %d %d %s\n", t(7, 3), (*u)(7, 3), v(7, 3), (*y)(7, 3), (*x)(1));
    return 0;
}
