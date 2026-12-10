#include <stdio.h>
struct S {
    unsigned int u3 : 3;
    unsigned int u31 : 31;
    unsigned int u32 : 32;
    unsigned long long ull31 : 31;
    unsigned long long ull32 : 32;
    unsigned long long ull33 : 33;
    unsigned long long ull64 : 64;
};
#define IS_UNS(x) ((x) - (x) - 1 > 0)
int main(void) {
    struct S s = { 1, 1, 1, 1, 1, 1, 1 };
    int flag = 1;
    double dv = (flag ? 1.5 : -2.5) + 0.5;
    double dv2 = (!flag ? 1.5 : -2.5) + 0.5;
    printf("%d %d %d %d %d %d %d %.1f %.1f\n",
        IS_UNS(1 ? s.u3 : 1),
        IS_UNS(1 ? s.u31 : 1),
        IS_UNS(1 ? s.u32 : 1),
        IS_UNS(1 ? s.ull31 : 1),
        IS_UNS(1 ? s.ull32 : 1),
        IS_UNS(1 ? s.ull33 : 1),
        IS_UNS(1 ? s.ull64 : 1),
        dv, dv2);
    return 0;
}
