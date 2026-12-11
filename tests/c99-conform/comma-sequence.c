// covers: C99-6.5.17
#include <stdio.h>
int main(void){int i=2,j; j=(i+=3,i*2);printf("%d %d\n",i,j);return 0;}
