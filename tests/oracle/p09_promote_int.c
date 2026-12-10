#include <stdio.h>
static unsigned char uc(int x){return (unsigned char)x;}
static signed char sc(int x){return (signed char)x;}
static unsigned short us(int x){return (unsigned short)x;}
int main(void){int a=uc(300),b=sc(200),c=us(-1);printf("%d %d %d\n",a,b,c);return 0;}
