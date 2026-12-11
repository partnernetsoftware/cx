// covers: C99-6.5.15
#include <stdio.h>
int main(void){int select=1;printf("%u\n",(select?-1:1U)>>31);return 0;}
