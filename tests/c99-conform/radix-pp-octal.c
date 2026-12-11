// covers: C99-6.4.4.1 6.10.1
#include <stdio.h>
#if 010 == 8 && 010 != 10
#define VALUE 19
#else
#define VALUE 27
#endif
int main(void){printf("%d\n",VALUE);return 0;}
