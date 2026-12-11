// covers: C99-6.7.8
#include <stdio.h>
struct P{int x,y,z;}; int main(void){struct P p={.z=8,.x=3};printf("%d %d %d\n",p.x,p.y,p.z);return 0;}
