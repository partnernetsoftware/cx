// covers: C99-6.10.3.1 C99-6.10.3.4
#include <stdio.h>

#define LEFT(x) RIGHT(x)
#define RIGHT(x) LEFT(x)
#define RAW(x) #x
#define TEXT(x) RAW(x)
#define PAREN(x) (x)
#define Q 17
int main(void) {
    puts(TEXT(LEFT(Q)));
    puts(TEXT(RIGHT(Q)));
    puts(TEXT(PAREN(PAREN(Q))));
    return 0;
}
