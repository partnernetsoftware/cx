// covers: C99-6.5.2.5
#include <stdio.h>
int main(void){int *a=(int[]){3,5,8};printf("%d\n",a[1]+a[2]);return 0;}
