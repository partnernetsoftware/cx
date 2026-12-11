// covers: C99-6.7.2.1
#include <stdio.h>
#include <stdlib.h>
struct P{int n;char a[];};int main(void){struct P *p=malloc(sizeof *p+4);if(!p)return 2;p->n=4;p->a[3]='Q';printf("%d %c\n",p->n,p->a[3]);free(p);return 0;}
