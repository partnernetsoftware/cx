#include <math.h>
#include <stdio.h>
#include <stdlib.h>
/* C99 7.20.1.3: white space, then at most one sign, then the number with nothing between. */
int main(void) {
    static const char *const t[] = {"-+7", "- 7", "+-7", "--7", "++7", "+ 7", "-\t7", "- .5", "-+.5", "+", "-", "-.", "- ", "-+", " -7", "\n\t +7", "-.5", "+.5", "-7.", ". 5", "-+inf", "- inf", "-inf", "+nan", "-+nan", "- 0x1p3", "-+0x1p3", "-0x1p3", "-0x", "-+0", "- 0", "-0", "7-", " - 7", "e5", "-e5", "+-e5", "", " ", "-a"};
    for (int i = 0; i < (int)(sizeof t / sizeof *t); i++) {
        char *e, *g; double d = strtod(t[i], &e); float f = strtof(t[i], &g); double a = atof(t[i]);
        printf("%d %.3f %d %.3f %d %.3f %d\n", i, d, (int)(e - t[i]), f, (int)(g - t[i]), a, signbit(d) != 0);
    }
    for (int i = 0; i < 12; i++) { double x = 9; int n = sscanf(t[i], "%lf", &x); printf("scan %d %d %.3f\n", i, n, x); }
    return 0;
}
