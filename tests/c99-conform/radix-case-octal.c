// covers: C99-6.4.4.1 6.8.4.2
#include <stdio.h>
static int f(int x){switch(x){case 010:return 42;default:return 9;}} int main(void){printf("%d %d\n",f(8),f(10));return 0;}
