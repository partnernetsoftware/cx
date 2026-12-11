// covers: C99-6.10.3
#include <stdio.h>

#define JOIN_RAW(a,b) a ## b
#define JOIN(a,b) JOIN_RAW(a,b)
#define SCI(e,s,n) JOIN(JOIN(e,s),n)

int main(void) {
    double a = SCI(25e,-,2);
    double b = SCI(0x1.8p,+,3);
    printf("%.2f %.2f\n", a, b);
    return 0;
}
