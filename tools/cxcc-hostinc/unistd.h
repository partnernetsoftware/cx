#ifndef CXCC_HOST_UNISTD_H
#define CXCC_HOST_UNISTD_H

#include_next <unistd.h>
#include <io.h>
#include <errno.h>

/* _commit flushes a CRT descriptor; it does not take a Win32 HANDLE. */
static int cxcc_fsync(int fd) {
    if (fd < 0) { errno = EBADF; return -1; }
    return _commit(fd);
}
#define fsync cxcc_fsync

#endif
