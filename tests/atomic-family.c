/* GCC source-level atomic families. Freestanding: no C11 header or OS imports. */
/* Check order values in expressions too, including the zero-valued relaxed order. */
static int calls;
static int orders(void) {
    return __ATOMIC_RELAXED != 0 || __ATOMIC_CONSUME != 1 || __ATOMIC_ACQUIRE != 2 ||
           __ATOMIC_RELEASE != 3 || __ATOMIC_ACQ_REL != 4 || __ATOMIC_SEQ_CST != 5;
}
static int operand(int i) { calls++; return i; }
static int *location(int *p) { calls++; return p; }
enum { word_lock_free = __atomic_always_lock_free(4, 0) };

struct Pair { unsigned int lo; unsigned int hi; } __attribute__((aligned(8)));

static int generic(void) {
    unsigned int value = 18, expected = 0, desired = 49, prior = 1;
    __atomic_load(&value, &expected, __ATOMIC_CONSUME);
    if (expected != 18) return 1;
    __atomic_store(&value, &desired, __ATOMIC_RELEASE);
    __atomic_exchange(&value, &expected, &prior, __ATOMIC_ACQ_REL);
    if (value != 18 || prior != 49) return 2;
    if (__atomic_compare_exchange(&value, &prior, &desired, 0, 5, 5) || prior != 18 || value != 18) return 3;
    if (!__atomic_compare_exchange(&value, &prior, &desired, 0, 4, 2) || prior != 18 || value != 49) return 4;
    struct Pair a = {1, 2}, b = {3, 4}, out = {0, 0};
    __atomic_exchange(&a, &b, &out, 5);
    if (a.lo != 3 || a.hi != 4 || out.lo != 1 || out.hi != 2) return 5;
    if (__atomic_compare_exchange(&a, &out, &b, 0, 3, 0) || out.lo != 3 || out.hi != 4) return 6;
    if (orders() || !__atomic_always_lock_free(8, 0) || __atomic_always_lock_free(16, 0)) return 7;
    int n = operand(4);
    if (!__atomic_is_lock_free(n, &value) || __atomic_is_lock_free(16, &value)) return 8;
    /* GCC may use a wider aligned operation. cx explicitly promises natural alignment. */
#ifdef __UNISA__
    if (__atomic_is_lock_free(4, (char *)&value + 1)) return 9;
#endif
    return 0;
}

static int widths(void) {
    unsigned char guard[3] = {17, 255, 19};
    if (__atomic_fetch_add(&guard[1], 1, 0) != 255 || guard[1] != 0) return 11;
    if (__atomic_test_and_set(&guard[1], 2) || !__atomic_test_and_set(&guard[1], 4)) return 12;
    __atomic_clear(&guard[1], 3);
    if (guard[0] != 17 || guard[1] || guard[2] != 19) return 13;
    signed char c = -3;
    if (__atomic_exchange_n(&c, 127, 5) != -3 || __atomic_add_fetch(&c, 1, 0) != -128) return 14;
    short h = -19, old = -1;
    if (__atomic_compare_exchange_n(&h, &old, 12, 0, 4, 2) || old != -19 || h != -19) return 15;
    if (!__atomic_compare_exchange_n(&h, &old, 12, 0, 4, 2) || old != -19 || h != 12) return 16;
    unsigned short u = 65535;
    if (__sync_add_and_fetch(&u, 1) != 0 || __sync_val_compare_and_swap(&u, 0, 65535) != 0 || u != 65535) return 17;
    volatile unsigned long long big = 0x80000000ffffffffULL;
    if (__atomic_fetch_add(&big, 1, 0) != 0x80000000ffffffffULL || big != 0x8000000100000000ULL) return 18;
    if (__sync_val_compare_and_swap(&big, 0x8000000100000000ULL, 2) != 0x8000000100000000ULL || big != 2) return 19;
    int v[3]; int *p = v;
    if (__atomic_fetch_add(&p, 4, 0) != v || p != v + 1) return 20;
    __atomic_store_n(&p, v + 2, __ATOMIC_RELEASE);
    if (__atomic_load_n(&p, __ATOMIC_ACQUIRE) != v + 2) return 21;
    long long s = -9;
    if (!word_lock_free || __sync_fetch_and_sub(&s, 3, &v[0]) != -9 || s != -12) return 22;
    if (__atomic_fetch_or(&s, 1, 0) != -12 || s != -11) return 23;
    return 0;
}

static int arithmetic(void) {
    int x = 10;
    if (__atomic_fetch_add(&x, 5, 0) != 10 || __atomic_fetch_sub(&x, 2, 1) != 15) return 31;
    if (__atomic_fetch_and(&x, 6, 2) != 13 || __atomic_fetch_or(&x, 8, 3) != 4) return 32;
    if (__atomic_fetch_xor(&x, 5, 4) != 12 || __atomic_fetch_nand(&x, 3, 5) != 9 || x != -2) return 33;
    if (__atomic_add_fetch(&x, 12, 0) != 10 || __atomic_sub_fetch(&x, 1, 1) != 9) return 34;
    if (__atomic_and_fetch(&x, 7, 2) != 1 || __atomic_or_fetch(&x, 6, 3) != 7) return 35;
    if (__atomic_xor_fetch(&x, 10, 4) != 13 || __atomic_nand_fetch(&x, 6, 5) != -5 || x != -5) return 36;
    if (__sync_fetch_and_add(&x, 15) != -5 || __sync_fetch_and_sub(&x, 1) != 10) return 37;
    if (__sync_fetch_and_and(&x, 5) != 9 || __sync_fetch_and_or(&x, 6) != 1) return 38;
    if (__sync_fetch_and_xor(&x, 2) != 7 || __sync_fetch_and_nand(&x, 6) != 5 || x != -5) return 39;
    if (__sync_add_and_fetch(&x, 9) != 4 || __sync_sub_and_fetch(&x, 1) != 3) return 40;
    if (__sync_and_and_fetch(&x, 1) != 1 || __sync_or_and_fetch(&x, 2) != 3) return 41;
    if (__sync_xor_and_fetch(&x, 4) != 7 || __sync_nand_and_fetch(&x, 5) != -6) return 42;
    if (__sync_bool_compare_and_swap(&x, 0, 1) || !__sync_bool_compare_and_swap(&x, -6, 1)) return 43;
    if (__sync_val_compare_and_swap(&x, 7, 4) != 1 || __sync_lock_test_and_set(&x, 3) != 1 || x != 3) return 44;
    __sync_lock_release(&x);
    __sync_synchronize();
    if (x) return 45;
    calls = 0;
    int e = 0;
    if (!__atomic_compare_exchange_n(location(&x), location(&e), operand(8), operand(0), operand(5), operand(2))) return 46;
    if (calls != 6 || e != 0 || x != 8) return 47;
    for (int i = 0; i < 6; i++) {
        __atomic_thread_fence(i);
        __atomic_signal_fence(i);
        int seen = 0;
        if (__atomic_compare_exchange_n(&x, &seen, 9, 1, i, 0) || seen != 8) return 48;
    }
    return 0;
}

int main(void) {
    int rc = generic();
    if (!rc) rc = widths();
    if (!rc) rc = arithmetic();
    return rc;
}
