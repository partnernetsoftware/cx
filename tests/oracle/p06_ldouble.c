#include <stdio.h>
int main(void){long double x=1.0L/3.0L;double d=(double)(x*3.0L);printf("%zu %.6f %.10Lf\n",sizeof(long double),d,x);return 0;}
