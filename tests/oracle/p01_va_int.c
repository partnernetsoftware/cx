#include <stdio.h>
#include <stdarg.h>
static long sum(int n, ...){va_list a;va_start(a,n);long s=0;for(int i=0;i<n;i++)s+=va_arg(a,int);va_end(a);return s;}
static long (*fp)(int,...)=sum;
int main(void){printf("%ld %ld %ld\n",sum(3,1,2,3),sum(9,1,2,3,4,5,6,7,8,9),fp(2,40,2));return 0;}
