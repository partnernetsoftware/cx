/* covers: C99-7.22 (expected refusal) */
#include <tgmath.h>
int main(void) { return (int)cabs(1.0); }
