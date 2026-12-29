// covers: C99-7.12
/* <math.h> comes in through a header of the program, not from the program itself. */
#include <stdio.h>
#include "pT_math_from_header.h"

int main(void) {
    printf("%.12g %.12g %.12g %.12g %.12g\n", length(3, 4), log2(10.0), exp2(0.5), fma(2, 3, 4), erf(0.5));
    return 0;
}
