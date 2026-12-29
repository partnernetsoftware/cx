/* %a/%A only with flags, width, precision or '*': no plain %a literal in this program, so the
 * writer must be enabled by parsing the whole conversion specification. Digits are glibc's. */
#include <stdio.h>

int main(void) {
#if defined(__linux__)
    printf("[%-+#012.3a]\n", 1.0);
    printf("[%*.*A]\n", 14, 2, -0.75);
    printf("%%a [% .0a]\n", 3.0);
#else
    puts("hexfloat flags: glibc digits only");
#endif
    return 0;
}
