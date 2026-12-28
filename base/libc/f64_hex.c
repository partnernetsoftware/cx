#include "fp_hex_digits.h"

/* printf %a/%A (and %La on x87): BITS is the double, or with WIDE the address of the x87
 * value; inf and nan print as %e does. */
static long cx_fp_a(char *dst, size_t cap, long pos, int wide, long bits, char sp, long width,
                    long prec, int flags) {
    char e = sp == 'a' ? 'e' : 'E';
    if (wide) {
        const unsigned long *x = (const unsigned long *)bits;
        int ef = (int)(x[1] & 32767UL);
        if (ef == 32767) return cx_f80_write(dst, cap, pos, x, e, width, prec, flags);
        return cx_fp_write_hex(dst, cap, pos, sp, width, prec, flags, (x[1] & 32768UL) != 0,
                               x[0] >> 60, x[0] << 4, 15, ef ? ef - 16386 : x[0] ? -16385 : 0);
    }
    int ef = (int)((bits >> 52) & 2047);
    unsigned long m = bits & 4503599627370495L;
    if (ef == 2047) return cx_f64_write(dst, cap, pos, bits, e, width, prec, flags);
    return cx_fp_write_hex(dst, cap, pos, sp, width, prec, flags, bits < 0, ef ? 1 : 0, m << 12, 13,
                           ef ? ef - 1023 : m ? -1022 : 0);
}
