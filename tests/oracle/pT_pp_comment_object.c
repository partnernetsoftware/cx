#include <stdio.h>

#define EMPTY_LINE // These characters are not replacement tokens.
#define EMPTY_BLOCK/* Neither are
                       these. */
#define COMMENTED_NUMBER 7 // A trailing comment must not eat the call's closing tokens.
#define MARKER /* prefix */ 4 /* suffix */
#define QUOTED "//literal /* text */"

struct EMPTY_LINE Node { int n; };
struct EMPTY_BLOCK Other { int n; };

int main(void) {
    struct Node a;
    struct Other b;
    a.n = COMMENTED_NUMBER + 1;
    b.n = MARKER + 1;
    printf("%d %d %s\n", a.n, b.n, QUOTED);
    return 0;
}
