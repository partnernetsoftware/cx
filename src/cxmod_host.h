/* Shared implementation for the CLI host module and the standalone drivers
   that link cxmod.c without the compiler's module graph. */
#ifndef CXMOD_HOST_H
#define CXMOD_HOST_H
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#if !defined(_WIN32)
#include <unistd.h>
#endif

static int cxm_native_errno(void) {
#if defined(_WIN32) && !defined(__MINGW32__)
    int *_ux_errno(void);
    return *_ux_errno();
#else
    return errno;
#endif
}

/* 0: no identity. 1: device and inode for alias resolution only.
   2: regular file with size and both timestamps for dependency checks. */
static int cxm_native_identity(const char *path, long long *id) {
    struct stat st;
    if (stat(path, &st) != 0) return 0;
#if defined(__CX_WIN_FILEID__)
    /* UCRT stat supplies no inode. The volume serial and 64-bit file index
       identify an open file but do not give the cache timestamp contract. */
    long _get_osfhandle(int fd);
    int GetFileInformationByHandle(long handle, unsigned int *info);
    unsigned int info[13];
    int fd = open(path, O_RDONLY, 0);
    if (fd < 0) return 0;
    long h = _get_osfhandle(fd);
    int ok = h != -1 && GetFileInformationByHandle(h, info);
    close(fd);
    if (!ok || !(info[11] || info[12])) return 0;
    id[0] = info[7];
    id[1] = (long long)(((unsigned long long)info[11] << 32) | info[12]);
    return 1;
#elif defined(_WIN32)
    /* A bootstrap without file ID imports must never guess equality. */
    return 0;
#else
    if (!st.st_ino) return 0;
    id[0] = (long long)st.st_dev; id[1] = (long long)st.st_ino;
    if (!S_ISREG(st.st_mode)) return 1;
    id[2] = (long long)st.st_size;
#if defined(__cx__)
    id[3] = st.st_mtime; id[4] = st.st_mtime_nsec;
    id[5] = st.st_ctime; id[6] = st.st_ctime_nsec;
#elif defined(__APPLE__)
    id[3] = st.st_mtimespec.tv_sec; id[4] = st.st_mtimespec.tv_nsec;
    id[5] = st.st_ctimespec.tv_sec; id[6] = st.st_ctimespec.tv_nsec;
#else
    id[3] = st.st_mtim.tv_sec; id[4] = st.st_mtim.tv_nsec;
    id[5] = st.st_ctim.tv_sec; id[6] = st.st_ctim.tv_nsec;
#endif
    return 2;
#endif
}

static int cxm_native_symlink(const char *path) {
#if !defined(_WIN32)
    int fd = open(path, O_RDONLY | O_NOFOLLOW, 0);
    if (fd >= 0) { close(fd); return 0; }
    if (errno == 40 || errno == 62) return 1;
#endif
    return 0;
}
#endif
