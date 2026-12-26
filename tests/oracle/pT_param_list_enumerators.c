// covers: C99-6.2.1
// covers: C99-6.7.2.2
/* The enumerators and enumeration tags that the parameter list of a function declares end with the list or, in a
   definition, with the body. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wvisibility"
#endif

enum { Q = 70 };
enum Sign { NEG = -1 };

int declared(enum M { Q = 5 } m);
static int list[Q];

static int defined(int x, enum M { P = 8, Q = 5 } m) {
    int a[Q];
    { enum { Q = 2 }; a[Q] = m + x; }
    return a[2] + Q * 10 + (int)sizeof a;
}
static int row(int n, int a[][Q]) { return a[1][n] + (int)sizeof a[0]; }
static int unsigned_sign(enum Sign { BIG = 9 } s) { return s - 10 > 0; }

/* one tag in several lists */
static int one(enum K { V = 1 } a) { return a + V; }
static int two(enum K { V = 20 } a) { return a + V; }

/* a tag that the list only uses is still the one that the file defines below */
static int mixed(enum Low *a, enum M { Q = 5, R } m, enum High *b) {
    enum M z = R;
    return a == 0 && b == 0 ? z + Q + m : 0;
}
enum Low { LOW = -4 };
enum High { HIGH = 4 };
enum M { Z = -9 };

int main(void) {
    static int t[2][70];
    enum Sign s = NEG;
    enum Low low = LOW;
    enum High high = HIGH;
    enum M m = Z;
    t[1][3] = 4;
    printf("%d %d %d\n", (int)(sizeof list / sizeof *list), Q, defined(1, 2));
    printf("%d %d %d\n", row(3, t), unsigned_sign(5), s < 0);
    printf("%d %d %d\n", one(1), two(1), mixed(0, 2, 0));
    printf("%d %d %d\n", low / 2, high / 2, m / 3);
    return 0;
}
