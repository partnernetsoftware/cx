// covers: C99-6.7.5.2 6.5.3.4
#include <stdio.h>
static int f(int n){int a[n];n=1;a[2]=7;return (int)(sizeof a/sizeof *a)+a[2]+n;} int main(void){printf("%d\n",f(4));return 0;}
