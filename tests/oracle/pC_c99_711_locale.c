// covers: C99-7.11
#include <locale.h>
#include <stdio.h>

int main(void) {
    const char *c1 = setlocale(LC_ALL, "C");
    const char *c2 = setlocale(LC_NUMERIC, "C");
    struct lconv *lc = localeconv();
    /* The C locale uses CHAR_MAX. A system libc can be built with a
       different plain-char signedness than this translation unit. */
    unsigned char digits = (unsigned char)lc->frac_digits;
    unsigned char unsigned_max = (unsigned char)-1;
    int unavailable = digits == unsigned_max || digits == unsigned_max / 2;
    printf("%s %s %s %d %d\n", c1, c2, lc->decimal_point,
           (int)lc->thousands_sep[0], unavailable);
    return unavailable ? 0 : 1;
}
