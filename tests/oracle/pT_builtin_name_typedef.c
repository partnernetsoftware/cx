// covers: C99-6.2.1
// covers: C99-6.7.7
/* No headers: these names belong to the program. */
int printf(const char *, ...);

#define TYPES(X) \
    X(pid_t) X(uid_t) X(clockid_t) X(ptrdiff_t) X(ssize_t) X(off_t) X(time_t) \
    X(int8_t) X(uint8_t) X(int16_t) X(uint16_t) X(int32_t) X(uint32_t) X(int64_t) X(uint64_t) \
    X(intptr_t) X(uintptr_t) X(intmax_t) X(uintmax_t) X(size_t) X(gid_t) X(clock_t) X(mode_t) \
    X(socklen_t) X(in_addr_t) X(in_port_t) X(sa_family_t) X(ino_t) X(dev_t) X(nfds_t) \
    X(FILE) X(DIR) X(va_list) X(wchar_t) X(bool) X(u8)
#define DECLARE(T) typedef unsigned char T; typedef unsigned char T;
TYPES(DECLARE)
typedef long long sig_atomic_t;

#define CHECK(T) do { \
    T a[3]; static T s; struct { T m; } r; T *p = a; \
    printf("%d %d %d %d %d %d\n", (int)sizeof(T), (int)sizeof a, (int)sizeof s, \
           (int)sizeof r.m, (int)sizeof *p, (int)(T)-1); \
} while (0);

static int parameter(va_list x) { return (int)sizeof x; }
int main(void) {
    TYPES(CHECK)
    {
#define LOCAL(T) typedef signed short T;
        TYPES(LOCAL)
        TYPES(CHECK)
    }
    TYPES(CHECK)
    printf("%d %d\n", (int)sizeof(sig_atomic_t), parameter(0));
    return 0;
}
