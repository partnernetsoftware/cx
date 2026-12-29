// covers: C99-6.7.2.2
/* C99 6.7.2p2: an enumeration specifier stands alone. */
int main(void) {
    enum { ONE = 1 } int x = ONE;
    return x;
}
