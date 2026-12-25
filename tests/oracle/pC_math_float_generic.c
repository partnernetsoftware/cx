/* spec: C99-7.12
 * The function that _Generic selects for a float is called. */
#include <math.h>
#include <stdio.h>
#define ROOT(x) _Generic((x), float: sqrtf, default: 0)(x)
#define LOW(x) _Generic((x), double: 0, float: floorf)(x)
#define POWER(x, y) _Generic((x), float: powf, long: 0)(x, y)

int main(void) {
    float x = 2.0f, y = -2.5f;
    printf("%.17g %.17g %.17g\n", (double)ROOT(x), (double)LOW(y), (double)POWER(x, 0.5f));
    printf("%.17g %d\n", (double)_Generic(y, float: fabsf, default: 0)(y), (int)sizeof ROOT(x));
    printf("%.5g\n", (double)_Generic(y, float: sinf, default: 0)(y));
    return 0;
}
