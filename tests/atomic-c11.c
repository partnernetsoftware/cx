/* C11 reference: clang -std=c11 tests/atomic-c11.c. Also run with GCC for
 * pointer compound assignment. cx must pass both pointer families together. */
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>

#define CHECK(expr) do { if (!(expr)) return __LINE__; } while (0)
#define ALIAS(A, T, value) do { \
    A obj = ATOMIC_VAR_INIT(value); \
    CHECK(sizeof(A) == sizeof(T) && _Alignof(A) == _Alignof(T)); \
    CHECK(atomic_is_lock_free(&obj) && atomic_load(&obj) == (T)(value)); \
} while (0)

typedef int *IntPtr;
typedef _Atomic(int) Counter;
struct Plain { char left; short half; int n; long wide; int *ptr; char right; };
struct Cell { char left; atomic_short half; Counter n; long _Atomic wide; _Atomic(IntPtr) ptr; char right; };
struct Triple { int v[3]; };
#define SAME_OFFSET(m) CHECK(offsetof(struct Cell, m) == offsetof(struct Plain, m))

static int layout(void) {
    CHECK(ATOMIC_BOOL_LOCK_FREE == 2 && ATOMIC_CHAR_LOCK_FREE == 2);
    CHECK(ATOMIC_SHORT_LOCK_FREE == 2 && ATOMIC_INT_LOCK_FREE == 2);
    CHECK(ATOMIC_LONG_LOCK_FREE == 2 && ATOMIC_LLONG_LOCK_FREE == 2 && ATOMIC_POINTER_LOCK_FREE == 2);
    ALIAS(atomic_bool, _Bool, 1);
    ALIAS(atomic_char, char, 42);
    ALIAS(atomic_schar, signed char, -91);
    ALIAS(atomic_uchar, unsigned char, 251);
    ALIAS(atomic_short, short, -30123);
    ALIAS(atomic_ushort, unsigned short, 60001);
    ALIAS(atomic_int, int, -70001);
    ALIAS(atomic_uint, unsigned int, 0xf1234567u);
    ALIAS(atomic_long, long, -70002L);
    ALIAS(atomic_ulong, unsigned long, 0xf1234567UL);
    ALIAS(atomic_llong, long long, -0x123456789LL);
    ALIAS(atomic_ullong, unsigned long long, 0xf123456789abcdefULL);
    ALIAS(atomic_size_t, size_t, 0x100000001ULL);
    ALIAS(atomic_ptrdiff_t, ptrdiff_t, -0x100000001LL);
    ALIAS(atomic_intptr_t, intptr_t, -0x100000002LL);
    ALIAS(atomic_uintptr_t, uintptr_t, 0x100000002ULL);
    ALIAS(atomic_intmax_t, intmax_t, -0x100000003LL);
    ALIAS(atomic_uintmax_t, uintmax_t, 0x100000003ULL);
    ALIAS(atomic_int_least8_t, int8_t, -75);
    ALIAS(atomic_uint_least8_t, uint8_t, 211);
    ALIAS(atomic_int_least16_t, int16_t, -13001);
    ALIAS(atomic_uint_least16_t, uint16_t, 50001);
    ALIAS(atomic_int_least32_t, int32_t, -90000);
    ALIAS(atomic_uint_least32_t, uint32_t, 0x81234567u);
    ALIAS(atomic_int_least64_t, int64_t, -0x123456789LL);
    ALIAS(atomic_uint_least64_t, uint64_t, 0x8123456789abcdefULL);
    ALIAS(_Atomic(int *), IntPtr, (int *)0);
    CHECK(sizeof(struct Cell) == sizeof(struct Plain) && _Alignof(struct Cell) == _Alignof(struct Plain));
    SAME_OFFSET(half);
    SAME_OFFSET(n);
    SAME_OFFSET(wide);
    SAME_OFFSET(ptr);
    SAME_OFFSET(right);
    return 0;
}

static atomic_int global = ATOMIC_VAR_INIT(11);
static int implicit(void) {
    static _Atomic int retained = 8;
    struct Cell c;
    c.left = 23;
    c.right = 45;
    c.half = -9;
    c.wide = -70000L;
    _Atomic int *p = &c.n;
    CHECK((*p = global) == 11 && c.n == 11);
    CHECK((*p)++ == 11 && ++c.n == 13 && retained-- == 8 && --retained == 6);
    CHECK((c.n += retained) == 19 && (*p -= 3) == 16);
    CHECK((c.n |= 7) == 23 && (*p ^= 5) == 18 && (c.n &= 15) == 2);
    CHECK(atomic_load(p) == 2 && atomic_fetch_add(&c.half, 2) == -9 && c.half == -7);
    CHECK(--c.wide == -70001L && c.left == 23 && c.right == 45);
    volatile Counter a[2];
    atomic_init(&a[0], -11);
    atomic_init(&a[1], 17);
    int i = 0, delta = 3;
    CHECK((a[i++] += delta++) == -8 && i == 1 && delta == 4);
    CHECK(a[i--]-- == 17 && i == 0 && a[1] == 16 && a[0] == -8);
    atomic_uchar bytes[3] = {17, 255, 19};
    CHECK(++bytes[1] == 0 && bytes[1]-- == 0 && bytes[1] == 255);
    CHECK(bytes[0] == 17 && bytes[2] == 19);
    atomic_ushort half = 65535;
    CHECK((half += 2) == 1 && (half -= 2) == 65535);
    atomic_ullong wide = 0x80000000ffffffffULL;
    CHECK(++wide == 0x8000000100000000ULL && (wide ^= 0x8000000000000000ULL) == 0x100000000ULL);
    return 0;
}

static int operations(void) {
    atomic_int x;
    atomic_init(&x, -4);
    CHECK(atomic_load(&x) == -4);
    atomic_store(&x, 10);
    CHECK(atomic_exchange(&x, 27) == 10 && x == 27);
    atomic_store_explicit(&x, 14, memory_order_release);
    CHECK(atomic_load_explicit(&x, memory_order_consume) == 14);
    CHECK(atomic_exchange_explicit(&x, 10, memory_order_acq_rel) == 14);
    CHECK(atomic_fetch_add(&x, 5) == 10 && atomic_fetch_sub(&x, 2) == 15);
    CHECK(atomic_fetch_and(&x, 6) == 13 && atomic_fetch_or(&x, 8) == 4);
    CHECK(atomic_fetch_xor(&x, 5) == 12 && x == 9);
    CHECK(atomic_fetch_add_explicit(&x, 7, memory_order_relaxed) == 9);
    CHECK(atomic_fetch_sub_explicit(&x, 1, memory_order_consume) == 16);
    CHECK(atomic_fetch_and_explicit(&x, 10, memory_order_acquire) == 15);
    CHECK(atomic_fetch_or_explicit(&x, 1, memory_order_release) == 10);
    CHECK(atomic_fetch_xor_explicit(&x, 3, memory_order_seq_cst) == 11 && x == 8);
    int expected = -1;
    CHECK(!atomic_compare_exchange_strong(&x, &expected, 41) && expected == 8 && x == 8);
    CHECK(atomic_compare_exchange_strong(&x, &expected, 41) && expected == 8 && x == 41);
    CHECK(!atomic_compare_exchange_weak(&x, &expected, 52) && expected == 41 && x == 41);
    /* A matching weak CAS may fail spuriously. Both outcomes preserve expected. */
    int ok = atomic_compare_exchange_weak_explicit(&x, &expected, 52, memory_order_acq_rel, memory_order_acquire);
    CHECK(expected == 41 && x == (ok ? 52 : 41));
    atomic_bool b;
    atomic_init(&b, 2);
    CHECK(atomic_load(&b) == 1);
    atomic_store(&b, 0);
    CHECK(!b);
    CHECK((b = 9) == 1 && b == 1 && atomic_exchange(&b, 0) == 1 && !b);
    _Bool prior = 1;
    CHECK(!atomic_compare_exchange_strong(&b, &prior, 1) && !prior && !b);
    CHECK(atomic_compare_exchange_strong(&b, &prior, 1) && b);
    return 0;
}

static int pointers(void) {
    int data[10];
    _Atomic(int *) cursor = data + 2;
    int * _Atomic other = data + 1;
    _Atomic IntPtr saved = data;
    CHECK(atomic_is_lock_free(&cursor) && cursor++ == data + 2 && cursor == data + 3);
    CHECK(++cursor == data + 4 && cursor-- == data + 4 && --cursor == data + 2);
    CHECK(atomic_exchange(&saved, cursor) == data && saved == data + 2);
    int *expected = data;
    CHECK(!atomic_compare_exchange_strong(&other, &expected, saved) && expected == data + 1);
    CHECK(atomic_compare_exchange_strong(&other, &expected, saved) && other == data + 2);
    /* GCC's stdatomic.h uses byte-based GCC builtins for pointer fetch. */
#if defined(__UNISA__) || defined(__clang__) || !defined(__GNUC__)
    ptrdiff_t step = 3;
    CHECK(atomic_fetch_add(&cursor, step++) == data + 2 && step == 4 && cursor == data + 5);
    CHECK(atomic_fetch_sub(&other, -2) == data + 2 && other == data + 4);
    CHECK(atomic_fetch_add_explicit(&saved, 4, memory_order_relaxed) == data + 2 && saved == data + 6);
    CHECK(atomic_fetch_sub_explicit(&cursor, 3, memory_order_acq_rel) == data + 5 && cursor == data + 2);
    struct Triple blocks[4];
    _Atomic(struct Triple *) block = blocks;
    CHECK(atomic_fetch_add(&block, 2) == blocks && block == blocks + 2);
    CHECK(atomic_fetch_sub(&block, 1) == blocks + 2 && block == blocks + 1);
#endif
    /* Clang 15 rejects C11 6.5.16.2 on atomic pointers. */
#if defined(__UNISA__) || !defined(__clang__)
    CHECK((cursor += 3) == data + 5 && (cursor -= 2) == data + 3);
#endif
    _Atomic int cells[2] = {5, 9};
    _Atomic int *p = cells;
    CHECK((*p)++ == 5 && atomic_fetch_add(p, 3) == 6 && *p == 9);
    CHECK(p++ == cells && p == cells + 1 && --*p == 8 && cells[0] == 9);
    return 0;
}

static atomic_flag flag = ATOMIC_FLAG_INIT;
static int flags(void) {
    volatile atomic_flag local = ATOMIC_FLAG_INIT;
    CHECK(!atomic_flag_test_and_set(&flag) && atomic_flag_test_and_set(&flag));
    CHECK(!atomic_flag_test_and_set_explicit(&local, memory_order_acquire));
    atomic_flag_clear(&flag);
    CHECK(!atomic_flag_test_and_set_explicit(&flag, memory_order_acq_rel));
    CHECK(atomic_flag_test_and_set(&local));
    atomic_flag_clear_explicit(&local, memory_order_release);
    CHECK(!atomic_flag_test_and_set(&local));
    return 0;
}

static int effects(void) {
    atomic_int a[2];
    int i = 0, v = 6, j = 0, k = 0, l = 0;
    int expected[2] = {6, 19};
    memory_order success[2] = {memory_order_acq_rel, memory_order_seq_cst};
    memory_order failure[2] = {memory_order_acquire, memory_order_relaxed};
    atomic_init(&a[i++], v++);
    CHECK(i == 1 && v == 7 && a[0] == 6);
    i = 0;
    CHECK(atomic_compare_exchange_strong_explicit(&a[i++], &expected[j++], v++, success[k++], failure[l++]));
    CHECK(i == 1 && j == 1 && k == 1 && l == 1 && v == 8 && expected[0] == 6 && a[0] == 7);
    i = 0;
    CHECK(!atomic_compare_exchange_weak_explicit(&a[i++], &expected[j++], v++, success[k++], failure[l++]));
    CHECK(i == 1 && j == 2 && k == 2 && l == 2 && v == 9 && expected[1] == 7 && a[0] == 7);
    i = 0;
    CHECK(atomic_fetch_xor(&a[i++], v++) == 7 && i == 1 && v == 10 && a[0] == 14);
    CHECK(kill_dependency(v++) == 10 && v == 11);
    i = 0;
    l = 1;
    atomic_store_explicit(&a[i++], v++, failure[l++]);
    CHECK(i == 1 && v == 12 && l == 2 && a[0] == 11);
    i = 0;
    l = 0;
    CHECK(atomic_load_explicit(&a[i++], failure[l++]) == 11 && i == 1 && l == 1);
    i = 0;
    k = 0;
    CHECK(atomic_exchange_explicit(&a[i++], v++, success[k++]) == 11);
    CHECK(i == 1 && v == 13 && k == 1 && a[0] == 12);
    k = 0;
    atomic_thread_fence(success[k++]);
    atomic_signal_fence(success[k++]);
    CHECK(k == 2);
    atomic_flag *f = &flag;
    atomic_flag_clear(f++);
    CHECK(f == &flag + 1 && !atomic_flag_test_and_set(--f) && f == &flag);
    return 0;
}

int main(void) {
    int rc = layout();
    if (!rc) rc = implicit();
    if (!rc) rc = operations();
    if (!rc) rc = pointers();
    if (!rc) rc = flags();
    if (!rc) rc = effects();
    return rc;
}
