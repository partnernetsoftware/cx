// covers: C99-7.8
#include <inttypes.h>
#include <stdio.h>

int main(void) {
    imaxdiv_t d = imaxdiv(-17, 5);
    char *end = 0;
    intmax_t a = imaxabs(-123456);
    intmax_t s = strtoimax("-42xyz", &end, 10);
    uintmax_t u = strtoumax("ff", 0, 16);
    printf("%lld %lld %lld %lld %c %llu\n",
           (long long)d.quot, (long long)d.rem,
           (long long)a, (long long)s, *end, (unsigned long long)u);
    return 0;
}
