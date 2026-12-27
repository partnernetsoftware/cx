// covers: C99-6.5.1.1
/* The type of a library function that is not known here still does not match another type. */
#include <stdio.h>
#include <unistd.h>
int main(void) { printf("%d\n", _Generic(chdir, int (*)(double): 1, default: 0)); return 0; }
