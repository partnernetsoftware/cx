/* Host-only adapters for the carried classic-18 generators. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../seed/sha256.h"

static char *nn_read(const char *path, size_t *n) {
    int fd = open(path, O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
    if (fd < 0) return NULL;
    struct stat st;
    if (fstat(fd, &st) || !S_ISREG(st.st_mode) || st.st_size < 0 ||
        (uintmax_t)st.st_size > SIZE_MAX - 1) { close(fd); return NULL; }
    size_t len = (size_t)st.st_size;
    char *buf = malloc(len + 1);
    if (!buf) { close(fd); return NULL; }
    size_t at = 0;
    ssize_t got;
    do {
        got = read(fd, buf + at, len + 1 - at);
        if (got > 0) at += (size_t)got;
    } while (at <= len && (got > 0 || (got < 0 && errno == EINTR)));
    int closed = close(fd);
    if (got || at != len || closed) { free(buf); return NULL; }
    buf[len] = 0;
    *n = len;
    return buf;
}

static int nn_write(const char *path, const void *p, size_t n) {
    FILE *f = fopen(path, "wbx");
    if (!f) return -1;
    int bad = fwrite(p, 1, n, f) != n;
    return fclose(f) || bad ? -1 : 0;
}

static void nn_sha256(const void *p, size_t n, char hex[65]) {
    static const char digits[] = "0123456789abcdef";
    Sha s;
    unsigned char out[32];
    sha_init(&s);
    sha_put(&s, p, n);
    sha_end(&s, out);
    for (int i = 0; i < 32; i++) {
        hex[2 * i] = digits[out[i] >> 4];
        hex[2 * i + 1] = digits[out[i] & 15];
    }
    hex[64] = 0;
}
