// covers: C99-6.2.4
#include <stdio.h>
static int f(void){static int a[3]={1,5,9};return ++a[1];} int main(void){int a=f();int b=f();printf("%d %d\n",a,b);return 0;}
