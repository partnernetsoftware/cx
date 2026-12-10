#include <stdio.h>
#include <stdarg.h>
static double avg(int n, ...){va_list a;va_start(a,n);double s=0;for(int i=0;i<n;i++)s+=va_arg(a,double);va_end(a);return s/n;}
static void vf(char*b,const char*f,...){va_list a;va_start(a,f);vsnprintf(b,64,f,a);va_end(a);}
int main(void){char b[64];vf(b,"%d-%s-%.2f",7,"x",2.5);printf("%.3f %.3f %s\n",avg(2,1.0,2.0),avg(10,1.,2.,3.,4.,5.,6.,7.,8.,9.,10.),b);return 0;}
