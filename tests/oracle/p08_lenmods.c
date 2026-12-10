#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
int main(void){char b[200];size_t z=123;ptrdiff_t t=-4;intmax_t j=-5;signed char hh=-3;short h=-2;unsigned long long u=18446744073709551615ULL;
snprintf(b,sizeof b,"%zu %zd %td %jd %hhd %hd %llu %lx %5.2s|%-4d|%04d|%X|%o",z,(ptrdiff_t)-1,t,j,hh,h,u,255UL,"abc",7,-3,255,8);puts(b);return 0;}
