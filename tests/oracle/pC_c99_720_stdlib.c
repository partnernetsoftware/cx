// covers: C99-7.20
#include <stdio.h>
#include <stdlib.h>

static int cmp_int(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    int arr[5] = {42, 7, 19, 3, 25};
    qsort(arr, 5, sizeof(int), cmp_int);
    int key = 19, miss = 99;
    int *found = (int *)bsearch(&key, arr, 5, sizeof(int), cmp_int);
    int *notfound = (int *)bsearch(&miss, arr, 5, sizeof(int), cmp_int);
    div_t d = div(-17, 5);
    ldiv_t ld = ldiv(1000000007L, 1000L);
    lldiv_t lld = lldiv(-9876543210LL, 1000LL);
    srand(12345U);
    int r1 = rand(), r2 = rand();
    srand(12345U);
    int r3 = rand(), r4 = rand();
    printf("%d %d %d %d %d\n", arr[0], arr[1], arr[2], arr[3], arr[4]);
    printf("%d %d\n", found ? *found : -1, notfound == NULL);
    printf("%d %ld %lld\n", abs(-42), labs(-100000L), llabs(-9876543210LL));
    printf("%d %d | %ld %ld | %lld %lld\n", d.quot, d.rem, ld.quot, ld.rem, lld.quot, lld.rem);
    printf("%d %d %d %d\n", r1 == r3, r2 == r4, r1 >= 0 && r1 <= RAND_MAX, EXIT_SUCCESS == 0 && EXIT_FAILURE != 0);
    return EXIT_SUCCESS;
}
