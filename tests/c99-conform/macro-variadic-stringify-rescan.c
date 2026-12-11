// covers: C99-6.10.3.1 C99-6.10.3.2 C99-6.10.3.4
#include <stdio.h>

#define VALUE 17
#define SUM(a, b) ((a) + (b))
#define ALIAS SUM
#define RAW(...) #__VA_ARGS__
#define EXPAND(...) RAW(__VA_ARGS__)
#define CALL(op, ...) op(__VA_ARGS__)

int main(void) {
    printf("%s|%s|%d\n", RAW(VALUE,  3), EXPAND(VALUE,  3), CALL(ALIAS, VALUE, 3));
    return 0;
}
