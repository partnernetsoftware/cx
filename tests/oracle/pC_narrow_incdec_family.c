#include <stdio.h>

#define UPDATE_WITH_PREFIX(X, LHS) do { \
    int a0 = ++LHS; \
    int a1 = X--; \
    int a2 = --LHS; \
    int a3 = X++; \
    printf("%d %d %d %d / %d\n", a0, a1, a2, a3, X); \
} while (0)
#define UPDATE(X) UPDATE_WITH_PREFIX(X, X)

struct Narrow {
    signed char sc;
    unsigned char uc;
    short ss;
    unsigned short us;
    _Bool flag : 1;
};
static signed char gsc;
static unsigned char guc = 255;
static short gss = -300;
static unsigned short gus = 65535;

int main(void) {
    signed char lsc = -7;
    unsigned char luc = 255;
    short lss = -300;
    unsigned short lus = 65535;
    static signed char ssc = -7;
    static unsigned char suc = 255;
    static short sss = -300;
    static unsigned short sus = 65535;
    struct Narrow m = {-7, 255, -300, 65535, 1};
    signed char dc = -7;
    unsigned char du = 255;
    short ds = -300;
    unsigned short dt = 65535;
    signed char *pc = &dc;
    unsigned char *pu = &du;
    short *ps = &ds;
    unsigned short *pt = &dt;
    signed char ac[2] = {-7, 91};
    unsigned char au[2] = {255, 92};
    short as[2] = {-300, 93};
    unsigned short at[2] = {65535, 94};
    UPDATE(lsc); UPDATE(luc); UPDATE(lss); UPDATE(lus);
    gsc = -7;
    UPDATE(gsc); UPDATE(guc); UPDATE(gss); UPDATE(gus);
    UPDATE(ssc); UPDATE(suc); UPDATE(sss); UPDATE(sus);
    UPDATE(m.sc); UPDATE(m.uc); UPDATE(m.ss); UPDATE(m.us);
    UPDATE_WITH_PREFIX((*pc), *pc); UPDATE_WITH_PREFIX((*pu), *pu);
    UPDATE_WITH_PREFIX((*ps), *ps); UPDATE_WITH_PREFIX((*pt), *pt);
    UPDATE(ac[0]); UPDATE(au[0]); UPDATE(as[0]); UPDATE(at[0]);
    UPDATE(m.flag);
    _Bool b = 1;
    int b0 = ++b;
    int b1 = b++;
    int b2 = --b;
    int b3 = b--;
    printf("bool: %d %d %d %d / %d\n", b0, b1, b2, b3, b);
    printf("neighbors: %d %d %d %d\n", ac[1], au[1], as[1], at[1]);
    return 0;
}
