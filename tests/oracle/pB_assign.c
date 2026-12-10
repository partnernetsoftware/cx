#include <stdio.h>
typedef struct {int n; int k; long v;} A;
static void bump(A a){a.n=99;a.v=5;}
int main(void){A x={1,2,3};A y;y=x;bump(y);y.k=8;printf("%d %d %ld %d\n",y.n,y.k,y.v,x.k);return 0;}
