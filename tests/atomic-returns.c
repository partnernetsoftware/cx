/* The failed CAS must write back the observed value but leave the object
 * unchanged. fetch_add and add_fetch differ even on a single processor. */
int main(void) {
    int value = 37, expected = 9;
    if (__atomic_compare_exchange_n(&value, &expected, 42, 0, 4, 2)) return 1;
    if (expected != 37 || value != 37) return 2;
    if (__atomic_fetch_add(&value, 5, 0) != 37 || value != 42) return 3;
    if (__atomic_add_fetch(&value, 5, 5) != 47 || value != 47) return 4;
    return 0;
}
