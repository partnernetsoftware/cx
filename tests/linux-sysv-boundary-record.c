/* k_rec is variadic in tests/linux-sysv-boundary-variadic-other.c, and this file passes it a record without knowing
 * that.  It is undefined in C; Tape cannot see at the call that the words are read from a row and must refuse with
 *   cx: CXM-tape-va-record: k_rec is variadic, and a file that declares it without '...' passes it a structure
 * (tools/check-linux-sysv-boundary.cx). */
extern void *dlopen(const char *, int);
struct Pair { long a, b; };
long k_rec(int, struct Pair);

int main(void) {
    struct Pair r = {2, 3};
    return k_rec(1, r) != 123;
}
