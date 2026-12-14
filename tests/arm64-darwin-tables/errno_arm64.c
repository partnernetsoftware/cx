/* expected: ETIME, ENODATA and ENOTSUP are defined on every target (Linux 62/61/95;
   Darwin 101/96/45) and usable in enum initializers, as proxy.ss does with ETIME */
#include <errno.h>
enum { V_TIME = -ETIME, V_NODATA = -ENODATA, V_NOTSUP = -ENOTSUP };
int main(void) { return V_TIME < 0 && V_NODATA < 0 && V_NOTSUP < 0 ? 0 : 1; }
