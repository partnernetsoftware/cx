#include <stdio.h>
static long f(int a,int b,int c,int d,int e,int g,int h,long i,char j,short k){return a+b*2+c*3+d*4+e*5+g*6+h*7+i*8+j*9+k*10;}
static double g(double a,double b,double c,double d,double e,double f2,double g2,double h,double i,double j,int n){return a+b+c+d+e+f2+g2+h+i*10+j*100+n;}
int main(void){printf("%ld %.1f\n",f(1,2,3,4,5,6,7,8,-1,-2),g(1,1,1,1,1,1,1,1,2,3,-7));return 0;}
