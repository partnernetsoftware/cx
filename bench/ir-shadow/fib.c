#include <stdio.h>
#ifndef BENCH_N
#define BENCH_N 35
#endif
static int fib(int n){return n<2?n:fib(n-1)+fib(n-2);}
int main(void){printf("%d\n",fib(BENCH_N));return 0;}
