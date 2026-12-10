#include <stdio.h>
struct Tf { double notional; };
static double total_for(int cur, const struct Tf *tf) {
    double total = 0.0;
    total += -(double)cur * tf->notional;
    total += -(double)(cur + 2) * tf->notional;
    return ((double)(long long)(total * 100.0 + 0.5)) / 100.0;
}
int main(void) {
    double x = 100.0, y = 0.1;
    x += 2.0 * y;
    y *= 0.1;
    printf("compound %.17g %.17g\n", x, y);
    double z = (x -= 2);
    x /= 4;
    printf("result %.17g %.17g\n", z, x);
    struct Tf tf;
    tf.notional = 11.25;
    printf("expected_usdt %.2f\n", total_for(-7, &tf));
    return 0;
}
