// covers: C11-6.5.1.1
/* C11 6.5.1.1p2: the type name of an association is no variably modified type. */
int main(void) {
    int n = 3, a[3];
    int (*p)[n] = &a;
    return _Generic(&a, __typeof__(*p) *: 0, default: 1) + (*p)[0] * 0;
}
