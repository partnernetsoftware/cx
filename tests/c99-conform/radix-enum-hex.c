// covers: C99-6.4.4.1 6.7.2.2
#include <stdio.h>
enum E { VALUE=0xA, NEXT }; int main(void){printf("%d %d\n",VALUE,NEXT);return 0;}
