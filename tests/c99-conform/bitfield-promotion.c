// covers: C99-6.3.1.1 6.7.2.1
#include <stdio.h>
struct Bits{unsigned int u:3;signed int s:4;};int main(void){struct Bits b={7,-3};printf("%d %d\n",~b.u,b.s+1);return 0;}
