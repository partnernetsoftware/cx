/* atoi and atol skip white space, take one sign and read decimal digits only. Every value fits an int. */
#include <stdio.h>
#include <stdlib.h>

static const char *text[] = {"0", "7", "801", "-801", "+5", "  -7x", "\t\n\v\f\r 12", "- 3", "+-4", "--5", "-", "", "x9",
                             "010", "0x1f", "2147483647", "-2147483648", "12.75", "-0", " +0042 6"};
struct S { const char *p; char a[8]; };

int main(void) {
    struct S s = {" -31", " +64"};
    char local[] = "\t-99";
    int sum = atoi("  -1") + atoi("+2") * 10 + (atoi("-3") < 0);
    for (unsigned i = 0; i < sizeof text / sizeof *text; i++) printf("%d %ld\n", atoi(text[i]), atol(text[i]));
    printf("%d %d %d %d %d\n", atoi(s.p), atoi(s.a), atoi(local), atoi(local + 1), sum);
    long wide = atoi("-6");
    printf("%ld %d\n", wide, atoi(" -8") / 3);
    return 0;
}
