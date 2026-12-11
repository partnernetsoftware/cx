// covers: C99-6.8.4.2 6.8.5.2
#include <stdio.h>
static int f(int n){int i=0;int k=(n+3)/4;switch(n%4){case 0:do {++i;case 3:++i;case 2:++i;case 1:++i;}while(--k>0);}return i;} int main(void){printf("%d %d\n",f(7),f(8));return 0;}
