/* The functions of the C library of CX on Windows give their int results in 64 bits: many call a function of Windows
 * whose int they hand on.  tests/spec/win_narrow_values.c has those functions; here the library takes the place of some. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int fails, checks;
/* no cast at the call: the conversion of a cast would extend the value once more */
#define IS(call, want) do { long long v = call; checks++; if (v != (want)) { fails++; printf("%s: %lld, not %lld\n", #call, v, (long long)(want)); } } while (0)
#define BELOW(call) do { long long v = call; checks++; if (v >= 0 || !(call < 0)) { fails++; puts(#call " is not below zero"); } } while (0)

int main(int argc, char **argv) {
    char text[8];
    int part = 0;
    (void)argv;
    BELOW(strcmp(argc ? "a" : "b", "b"));
    BELOW(memcmp(argc ? "a" : "b", "b", 1));
    BELOW(strncmp(argc ? "a" : "b", "b", 1));
    FILE *f = tmpfile();
    if (!f) return 1;
    IS(fgetc(f), EOF);
    IS(getc(f), EOF);
    IS(ungetc(EOF, f), EOF);
    IS(fseek(f, -1, SEEK_SET), -1);
    IS(fprintf(f, "%s", "x"), 1);
    IS(fflush(f), 0);
    IS(fscanf(f, "%d", &part), EOF);
    IS(fclose(f), 0);
    IS(snprintf(text, 4, "%d", -12345), 6);
    IS(sscanf("", "%d", &part), EOF);
    IS(sscanf("-7", "%d", &part), 1);
    IS(part, -7);
    IS(atoi("-7"), -7);
    IS(rename("cx-no-such-file", "cx-no-such-other"), -1);
    IS(remove("cx-no-such-file"), -1);
    IS(close(0), 0);
    IS(getchar(), EOF);
    printf("WIN_NARROW_LIBRARY %s checks=%d\n", fails ? "FAIL" : "PASS", checks);
    return fails != 0;
}
