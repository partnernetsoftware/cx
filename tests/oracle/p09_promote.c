#include <stdio.h>
static unsigned char uc(int x){return (unsigned char)x;} static signed char sc(int x){return (signed char)x;} static unsigned short us(int x){return (unsigned short)x;}
static float fl(float a,float b){return a*b;}
int main(void){int a=uc(300),b=sc(200),c=us(-1);float f=2.5f;printf("%d %d %d %.2f %.2f\n",a,b,c,fl(f,4.0f),f);return 0;}
