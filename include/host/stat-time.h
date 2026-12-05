#ifndef CXCC_HOST_STAT_TIME_H
#define CXCC_HOST_STAT_TIME_H

/* Native Linux libc exposes the POSIX timespec rather than the flat member
   in the freestanding driver headers. */
static long cxcc_host_mtime_nsec(const struct stat *st) {
    return (long)st->st_mtim.tv_nsec;
}

#endif
