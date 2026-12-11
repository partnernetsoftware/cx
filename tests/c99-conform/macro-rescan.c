// covers: C99-6.10.3.4
#include <stdio.h>
#define A F
#define F(x) ((x)+1)
#define APPLY(x) A(x)
int main(void){printf("%d\n",APPLY(20));return 0;}
