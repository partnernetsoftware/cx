#include <stdio.h>
/* Known codegen diff (cx old and new): a plain char array element loads
 * zero-extended (160) instead of sign-extended (-96), so comparing it with
 * (char)expr is wrong. cc prints "-96 0", cx prints "160 1". */
int main(void){ char buf[4]; long k=100,i=60; buf[0]=(char)(k+i);
 printf("%d %d\n",(int)buf[0], buf[0]!=(char)(k+i)); return 0;}
