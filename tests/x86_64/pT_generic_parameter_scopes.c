/* C99 6.2.1p7, 6.2.7p1: the names in a parameter list mean what they meant where the list stands. */
#include <stdio.h>
#define IS(e, type) _Generic(e, type: 1, default: 0)
#define ROW(label, a, b) printf("%s %d%d\n", label, a, b)
typedef int I;
typedef I J;
typedef double D;
enum E { A = -1 };
enum G { Q = 1 };
enum { N = 3 };
typedef enum { X = -1 } V;
struct S { int a; };
typedef struct S W;
typedef int (*Plain)(I);
typedef int (*Chain)(J);
typedef int (*Star)(I *);
typedef int (*Enum)(enum E);
typedef int (*Unsigned)(enum G);
typedef int (*Alias)(V);
typedef int (*Record)(struct S *);
typedef int (*Value)(struct S);
typedef int (*Nested)(int (*)(I));
typedef int (*Function)(int(I));
typedef int (*Named)(I D, double);
typedef int (*Rows)(int (*)[N]);
Plain plain;
Chain chain;
Star star;
Enum en;
Unsigned un;
Alias alias;
Record record;
Value value;
Nested nested;
Function function;
Named named;
Rows rows;
int later(I);
static int address(I *x) { return *x; }

static int parameter(Plain p, double I) { return IS(p, int (*)(int)) * 10 + (I > 0); }

int main(void) {
    int prototype(I);
    ROW("same", IS(plain, int (*)(I)), IS(plain, int (*)(double)));
    ROW("function", IS(function, int (*)(int (*)(int))), IS(function, int (*)(int(double))));
    ROW("name", IS(named, int (*)(int, D)), IS(named, int (*)(D, D)));
    ROW("later", IS(later, int (*)(int)), IS(later, int (*)(double)));
    ROW("block", IS(prototype, int (*)(int)), IS(prototype, int (*)(double)));
    {
        typedef double I;
        ROW("typedef", IS(plain, int (*)(int)), IS(plain, int (*)(I)));
        ROW("chain", IS(chain, int (*)(int)), IS(chain, int (*)(I)));
        ROW("star", IS(star, int (*)(int *)), IS(star, int (*)(I *)));
        ROW("nested", IS(nested, int (*)(int (*)(int))), IS(nested, int (*)(int (*)(I))));
        ROW("static", IS(address, int (*)(int *)), IS(address, int (*)(I *)));
        ROW("declared", IS(later, int (*)(int)), IS(prototype, int (*)(I)));
    }
    {
        double I = 0;
        ROW("object", IS(plain, int (*)(int)), IS(plain, int (*)(double)));
        (void)I;
    }
    {
        struct I { int a; };
        ROW("tag", IS(plain, int (*)(I)), IS(plain, int (*)(struct I)));
    }
    {
        enum E { B = -1 };
        ROW("enum", IS(en, int (*)(enum E)), IS(en, int (*)(int)));
        ROW("unsigned", IS(un, int (*)(unsigned)), IS(un, int (*)(int)));
    }
    {
        typedef enum { B = -1 } V;
        ROW("enum typedef", IS(alias, int (*)(V)), IS(alias, int (*)(int)));
    }
    {
        struct S { int a; };
        ROW("record", IS(record, int (*)(struct S *)), IS(record, int (*)(W *)));
        ROW("value", IS(value, int (*)(struct S)), IS(value, int (*)(W)));
    }
    {
        enum { N = 4 };
        ROW("extent", IS(rows, int (*)(int (*)[3])), IS(rows, int (*)(int (*)[N])));
    }
    printf("%d\n", parameter(0, 1));
    return 0;
}

int later(I x) { return x; }
