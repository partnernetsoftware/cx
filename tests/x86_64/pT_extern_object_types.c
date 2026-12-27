/* An extern declaration gives its object a type, whatever the declarator or the type looks like: sizeof was 8 for each
   of these, and _Generic took the default. */
#include <stdio.h>
struct S { int a, b, c; };
typedef struct S R;
int k;
R record;
char *text;
const char letter = 'l';
extern int (one), (many[3]), *(pointers[2]);
extern __typeof__(int) named, row[3], table[3][2];
extern __typeof__(k) other, *pointer;
extern __typeof__(record) whole, *part;
extern __typeof__(text) line;
extern __typeof__(letter) *constant;
extern const __typeof__(record) *watched; /* the qualifier stands before typeof */
extern __attribute__((aligned(16))) int wide, wider[3];
extern _Alignas(16) int apart, (*(nested[2]));
extern __signed__ char small;
_Bool truth;
extern __typeof__(truth) flag, flags[2], *mark;
extern __typeof__(_Bool) sign;
extern int (*call)(int), (*calls[3])(int), ((deep)[2]);
extern R (*make)(int), *(*find)(int);
extern double (*scale)(double);
extern long double *(far), (*farther)(int), (*rows)[3], (((*deeper))), *const (fixed_far), *(*mixed)[2]; /* pointers without a recorded type have a size */
static int next(int a) { return a + 1; }
static R build(int a) { R r = {a, a + 1, a + 2}; return r; }
static R *lookup(int a) { record.b = a; return &record; }
static double twice(double a) { return a * 2; }
struct own { int a; };
typedef struct own own;
typedef struct also { int a; } also;
static int hides(void) { /* these two are typedefs again in main */
    extern __typeof__(k) one;
    extern __typeof__(many) (own), (also);
    return one;
}
int main(void) {
    own first = {1};
    also second = {2};
    printf("%d %d %d\n", (int)sizeof(one), (int)sizeof(many), (int)sizeof(pointers) == 2 * (int)sizeof(void *));
    printf("%d %d %d\n", (int)sizeof named, (int)sizeof row, (int)sizeof(table));
    printf("%d %d %d %d\n", (int)sizeof(other), (int)sizeof(*pointer), (int)sizeof(whole), (int)sizeof(*part));
    printf("%d %d %d\n", (int)sizeof(wide) + (int)sizeof(apart), (int)sizeof(wider), (int)sizeof(small) + (int)(sizeof(nested) / sizeof(nested[0])));
    printf("%d %d\n", (int)sizeof(call) == (int)sizeof(void *), (int)(sizeof(calls) / sizeof(calls[0])) + (int)sizeof(deep));
    printf("%d %d %d %d\n", _Generic(one, int: 1, default: 0), _Generic(many, int *: 1, default: 0),
           _Generic(named, int: 1, default: 0), _Generic(small, signed char: 1, default: 0));
    printf("%d %d %d\n", _Generic(line, char *: 1, default: 0), _Generic(constant, const char *: 1, default: 0),
           _Generic(whole, struct S: 1, default: 0));
    printf("%d %d %d\n", _Generic(call, int (*)(int): 1, default: 0), _Generic(find, R *(*)(int): 1, default: 0),
           _Generic(scale, double (*)(double): 1, default: 0));
    printf("%d %d\n", (int)sizeof(far) == (int)sizeof(void *), (int)sizeof(farther) == (int)sizeof(void *));
    printf("%d %d\n", (int)(sizeof(rows) == sizeof(void *)) + (int)(sizeof(deeper) == sizeof(void *)),
           (int)(sizeof(fixed_far) == sizeof(void *)) + (int)(sizeof(mixed) == sizeof(void *)));
    {
        extern int (one), (*call)(int);
        extern __typeof__(k) other, row[3];
        extern __typeof__(int) named;
        extern R *(*find)(int);
        extern const __typeof__(k) *(fixed);
        extern const __typeof__(record) *seen;
        printf("%d %d\n", _Generic(watched, const R *: 1, default: 0), _Generic(seen, const R *: 1, default: 0));
        printf("%d %d %d %d\n", (int)sizeof(one), (int)sizeof(other), (int)sizeof(row), (int)sizeof(named));
        one = 5; other = 6; row[2] = 7; named = 8;
        printf("%d %d %d\n", _Generic(call, int (*)(int): 1, default: 0), _Generic(find, R *(*)(int): 1, default: 0),
               _Generic(fixed, const int *: 1, default: 0));
        printf("%d %d\n", call(2), find(9)->b);
    }
    printf("%d %d %d %d\n", one, other, row[2], named);
    printf("%d %d %d %d\n", calls[2](3), make(4).c, (int)scale(2.5), small);
    flag = 2; flags[1] = 4; sign = 8; /* a _Bool stays one */
    printf("%d %d %d ", flag, flags[1], sign);
    *mark = 0;
    printf("%d %d\n", flag, _Generic(flag, _Bool: 1, default: 0));
    {
        extern __typeof__(truth) flag, flags[2];
        flag = 2; flags[0] = 4;
        printf("%d %d\n", flag, flags[0]);
    }
    printf("%d %d %d\n", first.a + second.a, (int)sizeof(own) + (int)sizeof(also), hides());
    return 0;
}
typedef int (*Call)(int);
typedef R (*Make)(int);
typedef R *(*Find)(int);
typedef double (*Scale)(double);
int one, many[3], *pointers[2], named, row[3], table[3][2], other, *pointer, wide, wider[3];
_Alignas(16) int apart;
_Alignas(16) int *nested[2];
R whole, *part;
char *line;
const char *constant;
const R *watched, *seen;
signed char small = -3;
Call call = next, calls[3] = {next, next, next};
Make make = build;
Find find = lookup;
Scale scale = twice;
_Bool flag, flags[2], *mark = &flag, sign;
