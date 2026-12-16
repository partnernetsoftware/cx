#include <stdio.h>
#ifndef BENCH_N
#define BENCH_N 250
#endif
static double a[BENCH_N][BENCH_N],b[BENCH_N][BENCH_N],c[BENCH_N][BENCH_N];
int main(void){int n=BENCH_N;for(int i=0;i<n;i++)for(int j=0;j<n;j++){a[i][j]=i+j;b[i][j]=i-j;}
for(int i=0;i<n;i++)for(int j=0;j<n;j++){double s=0;for(int k=0;k<n;k++)s+=a[i][k]*b[k][j];c[i][j]=s;}printf("%.0f\n",c[7][9]);return 0;}
