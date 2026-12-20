/* Prototypes, comments and strings do not load anything: dlopen, dlsym. */
#include <stdio.h>
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

int main(void) {
    printf("%s\n", "dlopen and dlsym are not called");
    return 0;
}
