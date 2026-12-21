/* Exact powers through pow: integer exponents whose result is representable must come out exact on
 * every target and backend (cx-pkgs #148: win/arm64 printed pow(2,53) as 9007199254740981). */
#include <math.h>
#include <stdio.h>

int main(void) {
    volatile double two = 2.0, ten = 10.0, three = 3.0, half = 0.5, m3 = -3.0, seven = 7.0;
    printf("%.17g\n", pow(two, 53.0));
    printf("%.17g\n", pow(ten, 15.0));
    printf("%.17g\n", pow(ten, 22.0));
    printf("%.17g\n", pow(three, 20.0));
    printf("%.17g\n", pow(m3, 33.0));
    printf("%.17g\n", pow(seven, 18.0));
    printf("%.17g\n", pow(two, -60.0));
    printf("%.17g\n", pow(half, 64.0));
    printf("%.17g\n", pow(ten, -5.0));
    printf("%.17g\n", pow(two, 64.0));
    return 0;
}
