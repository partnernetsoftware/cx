#include <stdio.h>
static long f(int a,int b,int c,int d,int e,int g,int h,long i,char j,short k){return a+b*2+c*3+d*4+e*5+g*6+h*7+i*8+j*9+k*10;}
int main(void){printf("%ld\n",f(1,2,3,4,5,6,7,8,-1,-2));return 0;}
