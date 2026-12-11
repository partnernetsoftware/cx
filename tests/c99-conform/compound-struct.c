// covers: C99-6.5.2.5
#include <stdio.h>
struct P{int x,y;}; int main(void){struct P *p=&(struct P){.y=7,.x=2};printf("%d\n",p->y-p->x);return 0;}
