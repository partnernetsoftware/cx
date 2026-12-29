/* C99 7.20.1.3p2: one optional sign, directly before the number; otherwise nothing is
 * converted and *endptr is the start of the string. */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    static const char *const text[] = {
        "-+7", "+-7", "--7", "++7", "- 7", "+ 7", "-\t.5", " -+0x1p3", "-+inf", "- nan", "+-.5",
        "-", "+", " ", "", "-.", "-e1", "-7", "+7", " \t-7x", "-.5", "+0x1p3", "-inf", "007", ".25e1"
    };
    for (unsigned i = 0; i < sizeof text / sizeof *text; i++) {
        char *end;
        double d = strtod(text[i], &end);
        printf("[%s] %g %d %g\n", text[i], d, (int)(end - text[i]), atof(text[i]));
    }
    return 0;
}
