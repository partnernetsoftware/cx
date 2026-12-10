#include <errno.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    unsigned int word = (unsigned int)(41 / -21);
    unsigned long wide = (unsigned long)-1;
    char buf[96];
    int n = snprintf(buf, sizeof buf, "%u %x %X %o", word, word, word, word);
    if (n != 40 || strcmp(buf, "4294967295 ffffffff FFFFFFFF 37777777777") != 0) return 1;
    fprintf(stderr, "%u %x %X %o\n", word, word, word, word);
    errno = ENOENT;
    perror("open");
    if (errno != ENOENT) return 2;
    errno = EINVAL;
    perror("");
    if (errno != EINVAL) return 3;
    errno = 4096;
    perror(0);
    if (errno != 4096) return 4;
    errno = -2147483647 - 1;
    perror("other");
    if (errno != -2147483647 - 1) return 5;
    /* The oracle merges both streams. Emit stdout last so its buffering
     * cannot reorder it against the diagnostics above. */
    printf("%u %x %X %o\n", word, word, word, word);
    printf("%hhu %hx %lu %llx %zo\n", word, word, wide, (unsigned long long)wide, (size_t)wide);
    return 0;
}
