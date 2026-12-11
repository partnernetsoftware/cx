// covers: C99-6.7.8
#include <stdio.h>
struct Names { char exact[3]; char padded[5]; int guard; };
static struct Names names = {"abc", "xy", 91};
int main(void) {
    char exact[3] = "pqr";
    char padded[5] = "mn";
    printf("%c%c%c %c%c:%d:%d %d; %c%c%c %c%c:%d:%d\n",
           names.exact[0], names.exact[1], names.exact[2], names.padded[0], names.padded[1],
           names.padded[2], names.padded[4], names.guard, exact[0], exact[1], exact[2],
           padded[0], padded[1], padded[2], padded[4]);
    return 0;
}
