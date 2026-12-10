#include <stdio.h>
typedef struct {long a,b,c; int d;} B;
static B mk(long x){B r={x,x*2,x*3,(int)x+1};return r;}
static long use(B b,int k,B c){return b.a+b.b+b.c+b.d+k*1000+c.d*100000;}
int main(void){B q=mk(5);printf("%ld %ld %d %ld\n",q.a,q.c,q.d,use(q,7,mk(2)));return 0;}
