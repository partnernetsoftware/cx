// covers: C99-6.4.4.1 6.10.1
#include <stdio.h>
#if 0X0a == 10 && 0X0a != 8
#define VALUE 19
#else
#define VALUE 27
#endif
int main(void){printf("%d\n",VALUE);return 0;}
