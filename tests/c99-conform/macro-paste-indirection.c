// covers: C99-6.10.3.3 6.10.3.4
#include <stdio.h>
#define JOIN_(a,b) a##b
#define JOIN(a,b) JOIN_(a,b)
#define KEY va
int main(void){int value=29;printf("%d\n",JOIN(KEY,lue));return 0;}
