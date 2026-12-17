/* cx_fp_a for programs without a literal %a or %A conversion (cx_libc_need_hexfloat): a %a
 * reached through a format built at run time fails with EINVAL and a diagnostic instead of
 * printing nothing. */
static long cx_fp_a(char *dst, size_t cap, long pos, int wide, long bits, char sp, long width,
                    long prec, int flags) {
    const char msg[] = "printf: %a/%A is off: write one %a literal in the program source to enable it\n";
    write(2, msg, sizeof msg - 1);
    errno = EINVAL;
    return 2147483648L;
}
