/* oracle: the file and process calls of type int that the program leaves to
 * the headers have 32-bit results: -1 is negative, equals 4294967295u and
 * stays -1 in a long long, whatever the upper half of the register holds. */
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

/* each call three times: compared as unsigned, tested for its sign, widened */
#define FAILS(name, call) do { \
        int equal = (call) == 4294967295u, negative = (call) < 0; \
        long long wide = (call); \
        printf("%s %d %d %lld\n", name, equal, negative, wide); \
    } while (0)

int main(void) {
    struct stat st;
    FAILS("open", open("no-such-file", 0));
    FAILS("close", close(99));
    FAILS("fstat", fstat(99, &st));
    FAILS("fsync", fsync(99));
    FAILS("access", access("no-such-file", 0));
    FAILS("unlink", unlink("no-such-file"));
    FAILS("chmod", chmod("no-such-file", 0600));
    FAILS("rmdir", rmdir("no-such-dir"));
    FAILS("chdir", chdir("no-such-dir"));
    FAILS("mkdir", mkdir("no-such-dir/x", 0777));
    FAILS("rename", rename("no-such-file", "no-such-2"));
    printf("%d %d %d\n", 0u - getpid() > 0, getpid() < 0, open("no-such-file", 0) - 1u > 5);
    long long pid = getpid();
    printf("%d %d\n", pid > 0, pid < 4294967296);
    int text = puts("x") < 0, over = putchar('x') - 121u > 5;
    printf("\n%d %d\n", text, over);
    return 0;
}
