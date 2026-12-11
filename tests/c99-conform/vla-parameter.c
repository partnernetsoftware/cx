// covers: C99-6.7.5.2 6.7.5.3
#include <stdio.h>
static int f(int n,int a[][n]){return a[1][n-1];} int main(void){int a[2][3]={{1,2,3},{4,5,6}};printf("%d\n",f(3,a));return 0;}
