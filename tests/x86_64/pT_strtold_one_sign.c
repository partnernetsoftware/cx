/* C99 7.20.1.3: white space, then at most one sign, then the number with nothing between. */
#include <stdio.h>
#include <stdlib.h>
int main(void) {
    static const char *const t[] = {"-+7", "- 7", "--7", "+ 7", "-+.5", "-.", " -7", "-.5", "- inf", "-inf", "- 0x1p3", "-0x1p3", "-+0", "-0", " - 7", "-e5"};
    for (int i = 0; i < (int)(sizeof t / sizeof *t); i++) { char *e; long double v = strtold(t[i], &e); printf("%d %.3Lf %d\n", i, v, (int)(e - t[i])); }
    return 0;
}
