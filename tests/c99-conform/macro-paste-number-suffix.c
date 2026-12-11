// covers: C99-6.10.3.3 6.10.3.4 6.4.4.1
#include <stdio.h>

#define CAT_I(a, b) a##b
#define CAT(a, b) CAT_I(a, b)
#define WORD 0xff
#define SUFFIX ULL
#define CHOOSE_head(x) ((x) + 3U)

int main(void)
{
    unsigned long long a = CAT(WORD, SUFFIX);
    unsigned b = CAT(CHOOSE_, head)(8U);
    printf("%d %d %u\n", a == 255ULL, CAT(1, e2) == 100.0, b);
    return 0;
}
