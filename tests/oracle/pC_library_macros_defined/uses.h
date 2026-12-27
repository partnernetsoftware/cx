#include <errno.h>
#ifdef errno
static int header_errno = 1;
#else
static int header_errno = 0;
#endif
