/* An empty case range (LO > HI in the type of the switch) selects nothing; its label is still a place to fall into. */
#include <limits.h>
#include <stdio.h>
static int middle(int v) { switch (v) { case 1 ... 3: return 1; case 9 ... 6: return 2; default: return 3; } }
static int first(int v) { switch (v) { case 5 ... 4: return 1; case 7: return 2; case 8 ... 9: return 3; } return 4; }
static int last(int v) { switch (v) { case 7: return 1; default: return 2; case 3 ... -3: return 3; } }
static int alone(int v) { switch (v) { case INT_MAX ... INT_MIN: return 1; } return 2; }
static int def_first(int v) { switch (v) { default: return 1; case 2 ... 1: return 2; case 4: return 3; } }
static int fall(int v) {
    int r = 0;
    switch (v) {
    case 1: r += 1;
    case 9 ... 6: r += 10; /* falls through */
    case 2: r += 100; break;
    case 8 ... 7: r += 1000;
    default: r += 10000;
    }
    return r;
}
static int uns(unsigned v) {
    switch (v) { case 0xfffffff0u ... 5: return 1; case -1 ... 1: return 2; case 0x80000000u: return 3; default: return 4; }
}
static int uns_full(unsigned v) { switch (v) { case 2 ... 0xfffffffeu: return 1; default: return 2; } }
static int wide(long long v) {
    switch (v) {
    case 5000000000LL ... -5000000000LL: return 1;
    case LLONG_MAX ... LLONG_MIN: return 2;
    case 6000000000LL ... 6000000001LL: return 3;
    default: return 4;
    }
}
static int uwide(unsigned long long v) {
    switch (v) {
    case 0xffffffffffffffffULL ... 0: return 1;
    case 0x8000000000000000ULL ... 0x7fffffffffffffffULL: return 2;
    case 3 ... 0x7000000000000000ULL: return 3;
    default: return 4;
    }
}
static int narrow(signed char v) { switch (v) { case 1 ... -1: return 1; case -128 ... -2: return 2; default: return 3; } }
static int nested(int a, int b) {
    switch (a) {
    case 4 ... 2: return 1;
    case 3:
        switch (b) { case 9 ... 1: return 2; case 5: break; default: return 3; }
        return 4;
    case 6 ... 5: return 5;
    }
    return 6;
}
static int loop(int n) {
    int r = 0;
    for (int i = 0; i < n; i++) {
        switch (i) { case 7 ... 3: r += 100; break; case 4: continue; default: r += 2; }
        r++;
    }
    return r;
}
int main(void) {
    static const int ints[] = {INT_MIN, INT_MIN + 1, -4, -3, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, INT_MAX - 1, INT_MAX};
    static const long long wides[] = {LLONG_MIN, -5000000000LL, -1, 0, 3, 5000000000LL, 6000000000LL, LLONG_MAX};
    for (int i = 0; i < 12; i++) printf("%d", middle(i));
    printf("\n");
    for (int i = 0; i < (int)(sizeof ints / sizeof ints[0]); i++) {
        int v = ints[i];
        printf("%d: %d %d %d %d %d %d %d %d %d\n", v, middle(v), first(v), last(v), alone(v), def_first(v), fall(v),
               uns((unsigned)v), uns_full((unsigned)v), nested(3, v) * 10 + nested(v, 0));
    }
    for (int i = 0; i < (int)(sizeof wides / sizeof wides[0]); i++)
        printf("%lld: %d %d\n", wides[i], wide(wides[i]), uwide((unsigned long long)wides[i]));
    for (int i = -128; i < 128; i += 17) printf("%d", narrow((signed char)i));
    printf(" %d\n", loop(10));
    return 0;
}
