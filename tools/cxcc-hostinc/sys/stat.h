#ifndef CXCC_HOST_SYS_STAT_H
#define CXCC_HOST_SYS_STAT_H

#include_next <sys/stat.h>

/* The CRT does not report these types; keep the POSIX predicates available
   for a mode supplied by a CX caller. */
#ifndef S_ISLNK
#define S_ISLNK(mode) (((mode) & _S_IFMT) == 0120000)
#endif
#ifndef S_ISSOCK
#define S_ISSOCK(mode) (((mode) & _S_IFMT) == 0140000)
#endif

#endif
