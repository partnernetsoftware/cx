/* covers: C99-7.6 (expected refusal) */
#include <fenv.h>
int main(void) { fexcept_t fl; return fesetexceptflag(&fl, FE_ALL_EXCEPT); }
