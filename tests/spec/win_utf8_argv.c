/* Every argv entry after argv[0] as hex bytes, then whether argv[argc] is the null pointer
   (C11 5.1.2.2.1).  On Windows the PE manifest asks for the UTF-8 active code page, so the
   entries are the UTF-8 encoding of the command line whatever the system ANSI code page is. */
#include <stdio.h>

int main(int argc, char **argv) {
    printf("ARGC %d\n", argc);
    for (int i = 1; i < argc; i++) {
        printf("ARG %d ", i);
        for (const unsigned char *p = (const unsigned char *)argv[i]; *p; p++) printf("%02x", *p);
        printf("\n");
    }
    printf("ARGV_END %d\n", argv[argc] == 0);
    return 0;
}
