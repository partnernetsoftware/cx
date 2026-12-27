// covers: C11-6.5.1.1
/* C11 6.5.1.1p2: the type name of an association is no variably modified type. */
int main(void) {
    int n = 3, a[3], v[n];
    v[0] = 0;
    return _Generic(&a, __typeof__(v) *: 0, default: 1) + v[0];
}
