/* The old value of an unsigned n++ / n-- widened to 64 bits, after memcpy and after a wrap with no address taken. */
#include <stdio.h>
#include <string.h>
static unsigned gu; static long long ex(long long v){return v;}
int main(void){unsigned n; long long y; unsigned src = 0; memcpy(&n, &src, sizeof src); y = (long long)(n--); printf("%lld ",y); y += (long long)(n--); printf("%lld ",y); unsigned m=0; y=m--; printf("%lld ",y); y=m--; printf("%lld ",y); y=m++; printf("%lld ",y); memcpy(&gu,&src,4); gu--; y=gu--; printf("%lld %lld %u\n",y,ex(gu++),n); return 0;}
