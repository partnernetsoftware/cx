/* C99 6.5.8, 6.5.9 with long double: < > <= >= bind tighter than == and !=. */
#include <stdio.h>
int main(void) {
    for (int i = 0; i < 9; i++) for (int s = -1; s < 3; s++) {
        long double a = i % 3 - 1.5L, b = i / 3 - 1.5L;
        printf("%d %d %d%d%d%d%d%d%d%d\n", i, s, s != a > b, s == a < b, a < b != b < a, a <= b == s, s != a >= b, s == a == b > a, a == s < 1, s == a < b == s);
    }
    return 0;
}
