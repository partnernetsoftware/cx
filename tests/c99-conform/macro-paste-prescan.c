// covers: C99-6.10.3.1 6.10.3.3 6.10.3.4 6.4.4.4
#include <stdio.h>
#define RAW(a,b) a##b
#define PASTE(a,b) RAW(a,b)
#define PREFIX var
#define var_right 17
#define PREFIX_right 31
int main(void) {
    int ordinary = 'v' != '\v' && 'a' != '\a';
    printf("%d %d %d %d\n", RAW(PREFIX,_right), PASTE(PREFIX,_right),
           PASTE(1,2), ordinary);
    return 0;
}
