// covers: C99-6.4.4.1 6.5.2.1
#include <stdio.h>
int main(void){int a[9]={0};a[0x8]=19;printf("%d\n",a[8]);return 0;}
