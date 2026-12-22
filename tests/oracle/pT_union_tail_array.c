/* Regression test: C89 trailing 1-element array member in a union on both default and Tape backends. */
#include <stdio.h>
#include <stdlib.h>

union U_long_last { long l; long a[1]; };
union U_char { int tag; unsigned char b[1]; };
union U_dbl { long tag; double d[1]; };

int main(void) {
    union U_long_last *u1 = (union U_long_last *)malloc(sizeof(union U_long_last) + 4 * sizeof(long));
    long s1 = 0;
    for (int i = 0; i < 5; i++) u1->a[i] = i * 7;
    for (int i = 0; i < 5; i++) s1 += u1->a[i];
    free(u1);

    union U_char *u3 = (union U_char *)malloc(sizeof(union U_char) + 16);
    int s3 = 0;
    for (int i = 0; i < 16; i++) u3->b[i] = (unsigned char)(i + 3);
    for (int i = 0; i < 16; i++) s3 += u3->b[i];
    free(u3);

    union U_dbl *u4 = (union U_dbl *)malloc(sizeof(union U_dbl) + 3 * sizeof(double));
    double s4 = 0.0;
    for (int i = 0; i < 4; i++) u4->d[i] = (double)(i + 1) * 0.5;
    for (int i = 0; i < 4; i++) s4 += u4->d[i];
    free(u4);

    printf("%ld %d %.1f\n", s1, s3, s4);
    return 0;
}
