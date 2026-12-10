#include <stdio.h>
#include <stdarg.h>
static long vsum(int n, ...){va_list ap;long s=0;int i;va_start(ap,n);for(i=0;i<n;i++){s=s*3+va_arg(ap,int);}va_end(ap);return s;}
int main(void){long r=vsum(9,1,2,3,4,5,6,7,8,9);printf("%ld %ld\n",r,vsum(2,-5,7));return (int)(r%100);}
