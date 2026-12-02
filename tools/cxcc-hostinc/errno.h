#ifndef CXCC_HOST_ERRNO_H
#define CXCC_HOST_ERRNO_H

#include_next <errno.h>

/* MinGW does not expose ESTALE. Use the Windows WSAESTALE value, outside the
   CRT errno range; the Linux value 116 collides with MinGW's ENETDOWN. */
#ifndef ESTALE
#define ESTALE 10070
#endif

#endif
