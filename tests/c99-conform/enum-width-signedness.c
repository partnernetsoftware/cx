// covers: C99-6.7.2.2 6.3.1.1
#include <limits.h>
#include <stdio.h>
enum SignedRange { Low = -32769, Zero = 0, High = 32768 };
static int from_enum(enum SignedRange n) { return n; }
int main(void) {
    enum SignedRange n = Low;
    printf("%d %d %d %d %d\n", sizeof Low == sizeof(int), Low < 0, n < Zero,
           from_enum(n), from_enum(High));
    return 0;
}
