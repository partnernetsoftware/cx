#include <stdio.h>
#ifndef BENCH_N
#define BENCH_N 3000
#endif
int main(void){unsigned h=2166136261u;for(int r=0;r<BENCH_N;r++)for(int i=0;i<10000;i++){h^=(unsigned)(i*r);h*=16777619u;}printf("%u\n",h);return 0;}
