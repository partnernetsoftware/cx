// covers: C99-6.10.3.2
#include <stdio.h>

#define RAW(x) #x
#define EXPAND(x) RAW(x)
#define REPL a + b

int main(void)
{
    printf("[%s][%s][%s][%s][%s]\n", RAW(), RAW(REPL), EXPAND(REPL),
           RAW(  a /* gap */  +   b  ), RAW("x\\y"));
    return 0;
}
