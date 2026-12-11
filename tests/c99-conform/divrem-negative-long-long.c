// covers: C99-6.5.5
#include <stdio.h>
static void report(long long a, long long b) { printf("%lld %lld\n", a/b, a%b); }
int main(void) {
    report(-9007199254740993LL, 7LL);
    report(9007199254740993LL, -7LL);
    report(-9007199254740993LL, -7LL);
    report(-3LL, 7LL);
    return 0;
}
