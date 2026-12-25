// covers: C99-6.5.2.2 C99-6.3.2.1
/* *f of a pointer to function is the function, whatever it returns */
#include <stdio.h>

struct pair { int a, b; };
typedef int (*num)(int);
typedef char *(*str)(int);
typedef struct pair *(*rec)(int);
typedef double *(*dbl)(double, int);
typedef void *(*any)(int);
typedef int **(*deep)(int);

static char text[8] = "abcdef";
static struct pair pairs[3] = {{1, 2}, {3, 4}, {5, 6}};
static double cell[2];
static int value = 41, *link = &value;

static int one(int a) { return a + 1; }
static int two(int a) { return a + 2; }
static char *at(int i) { return text + i; }
static char *end(int i) { return text + 6 - i; }
static struct pair *pick(int i) { return pairs + i; }
static double *put(double v, int i) { cell[i] = v * 2; return cell + i; }
static void *raw(int i) { return text + i; }
static int **chain(int i) { return &link; }
static int hits;
static void note(void) { hits++; }

static str names[2] = {at, end};
typedef void (*hook)(void);
static hook hooks[3] = {note, note, note};

struct box {
    str s;
    str *ps;
    num n;
    rec r;
    str list[2];
    char *(*plain)(int);
};

static int len(const char *s) { int n = 0; while (s[n]) n++; return n; }
static int sum(struct pair *p) { return p->a * 10 + p->b; }
static double twice(double *p) { return *p * 2; }
static int follow(int **p) { return **p; }

static int param(str f, char *(*g)(int), char *h(int), num *v, str *w) {
    return len((*f)(1)) * 1000 + len((*g)(2)) * 100 + len((*h)(3)) * 10 + (*v)(1) + v[1](1) + len((*w)(1)) + len((*w[1])(1));
}

int main(void) {
    str f = at;
    char *(*g)(int) = end;
    rec r = pick;
    dbl d = put;
    any v = raw;
    deep c = chain;
    puts((*f)(1));
    puts((*g)(2));
    puts((*names[1])(3));
    printf("%d %d\n", sum((*r)(1)), sum((*r)(2)));
    printf("%.2f\n", twice((*d)(1.25, 1)));
    puts((char *)(*v)(2));
    printf("%d\n", follow((*c)(0)));

    str *p = names;
    puts((*p)(1));
    puts(p[1](4));
    *p = end;
    puts(names[0](3));
    *p = at;
    num nums[3] = {one, two, one};

    struct box b = {at, names, one, pick, {at, end}, end}, *o = &b;
    puts((*b.s)(1));
    puts((*o->s)(2));
    puts((*o->plain)(2));
    puts((*o->list[1])(1));
    printf("%d %d\n", (*o->n)(1), sum((*o->r)(2)));

    hook *h = hooks;
    (*h)();
    (*hooks[1])();
    h[2]();
    printf("%d\n", hits);
    printf("%d\n", param(at, end, at, nums, names));
    return 0;
}
