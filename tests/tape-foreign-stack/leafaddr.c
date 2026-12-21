/* Leaf stack checks (2:cc): a leaf whose value is taken after its body has one canonical address, its
 * checked entry.  The value taken in main, a static initializer here, a static initializer in another unit
 * (leafaddr.unit2.c), a copy made by the C library (memcpy) and one sorted by it (qsort over function
 * pointers) must all compare equal, and calls through them must work.  tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef int (*fn)(int);
int leafv(int x) { return x + 1; }
static int leafw(int x) { return x + 2; }
extern const fn unit2_ptr;
static const fn init_ptr = leafv;
static int by_addr(const void *a, const void *b) {
    fn p, q;
    memcpy(&p, a, sizeof p);
    memcpy(&q, b, sizeof q);
    unsigned long x = (unsigned long)p, y = (unsigned long)q;
    return (x > y) - (x < y);
}
int main(void) {
    fn a = leafv, copy = 0;
    memcpy(&copy, &a, sizeof a);
    fn v[4] = {leafw, leafv, unit2_ptr, init_ptr};
    qsort(v, 4, sizeof v[0], by_addr);
    int sorted = 0;
    for (int i = 0; i < 4; i++) sorted += v[i] == leafv;
    printf("main=init:%d main=unit2:%d main=c_copy:%d sorted_leafv:%d call:%d,%d,%d,%d\n", a == init_ptr,
           a == unit2_ptr, a == copy, sorted, a(1), init_ptr(2), unit2_ptr(3), copy(4));
    return 0;
}
