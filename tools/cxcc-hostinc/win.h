/* The Windows host bridge includes the SDK without defining min and max
   macros in user CX translation units. */
#ifndef CXCC_HOST_WIN_H
#define CXCC_HOST_WIN_H
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <sys/stat.h>
#include <windows.h>
#endif
