#include <stdio.h>
int main(void){const char *s="abcdefgh";int n;for(n=0;n<=9;n+=3)printf("[%.*s]",n,s);printf("[%*d][%-*d]\n",6,42,4,7);return 0;}
