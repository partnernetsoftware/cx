/* covers: C99-7.3 (expected refusal) */
#include <complex.h>
int main(void) { double _Complex z = 1.0; return (int)creal(z); }
