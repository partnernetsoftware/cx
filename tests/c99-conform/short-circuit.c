// covers: C99-6.5.13 6.5.14
#include <stdio.h>
int main(void){int n=0;int a=0&&++n,b=1||++n;printf("%d %d %d\n",a,b,n);return 0;}
