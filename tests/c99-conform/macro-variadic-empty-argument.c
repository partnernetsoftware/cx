// covers: C99-6.10.3
#include <stdio.h>

#define SECOND(a, b) b
#define FORWARD(...) SECOND(__VA_ARGS__)
#define TEXT(...) #__VA_ARGS__
#define RESCAN(...) TEXT(__VA_ARGS__)
#define ITEMS , 37

int main(void) {
    printf("%d [%s] [%s] %d\n", FORWARD(ITEMS), RESCAN(), RESCAN(ITEMS),
           FORWARD((1, 2), 43));
    return 0;
}
