/* Names the loader only here and in a string: dlopen, dlsym. A static program on every target. */
#include <stdio.h>

int main(void) {
    printf("%s\n", "dlopen and dlsym are not called");
    return 0;
}
