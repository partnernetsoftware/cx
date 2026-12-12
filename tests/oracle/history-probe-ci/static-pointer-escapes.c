#include <stdio.h>

static const char *octal = "\101!";
static const char *hexadecimal = "\x42!";
static const char *plain = "A!";

int main(void) {
    if (plain[0] != 65 || plain[1] != 33 || plain[2]) return 8;
    printf("octal=%s hex=%s plain=%s\n", octal, hexadecimal, plain);
    int failures = 0;
    if (octal[0] != 65 || octal[1] != 33 || octal[2]) failures += 1;
    if (hexadecimal[0] != 66 || hexadecimal[1] != 33 || hexadecimal[2]) failures += 2;
    return failures;
}
