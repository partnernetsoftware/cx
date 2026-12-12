// covers: C99-5.2.4.2.2 (long double <float.h> macros LDBL_DIG and LDBL_EPSILON)
#include <float.h>
#include <stdio.h>

int main(void) {
    printf("%d %d\n", LDBL_DIG >= 15, LDBL_EPSILON > 0.0L);
    return 0;
}
