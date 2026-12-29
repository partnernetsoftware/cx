/* oracle: a file or process function of type int that the program calls without any declaration has the type int: its size,
 * its value against 4294967295u and its value in a long long tell it from a long, evaluated or not. An empty path names no file.
 * clang 16 and gcc 14 make such a call an error, also with -w. The C library of Windows has no fsync and ends a program that
 * closes a file it never opened. */
#pragma GCC diagnostic ignored "-Wimplicit-function-declaration"
int printf(const char *, ...);

#define TYPE(name, call) do { \
        long long wide = (call); \
        printf("%s %d %d %d %d %lld\n", name, (int)sizeof(call), (int)sizeof(0 ? (call) : 0), (call) == 4294967295u, \
               (call) == 4294967295ULL, wide); \
    } while (0)

int main(void) {
#ifdef _WIN32
    printf("close %d fsync %d\n", (int)sizeof(close(99)), (int)sizeof(fsync(99)));
#else
    TYPE("close", close(99));
    TYPE("fsync", fsync(99));
#endif
    TYPE("open", open("", 0));
    TYPE("access", access("", 0));
    TYPE("unlink", unlink(""));
    TYPE("chmod", chmod("", 0600));
    TYPE("rmdir", rmdir(""));
    TYPE("chdir", chdir(""));
    TYPE("mkdir", mkdir("", 0777));
    TYPE("rename", rename("", ""));
    printf("getpid %d %d\n", (int)sizeof(getpid()), 0u - getpid() > 0);
    return 0;
}
