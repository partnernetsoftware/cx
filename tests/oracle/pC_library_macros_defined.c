/* A macro of a library header is defined for #ifdef and #if from the inclusion on. */
#if defined(NULL) || defined(EOF) || defined(errno) || defined(stdout)
#error before the headers
#endif
#include <stddef.h>
#ifndef NULL
#error NULL
#endif
#ifdef EOF
#error EOF comes with stdio.h
#endif
#include <stdio.h>
#include <stdarg.h>
#include <setjmp.h>
#include "pC_library_macros_defined/uses.h"

#if !defined EOF || EOF >= 0 || !defined SEEK_SET || SEEK_SET != 0 || SEEK_CUR != 1 || SEEK_END != 2
#error stdio.h
#endif
#if !defined(stdin) || !defined(stdout) || !defined(stderr)
#error streams
#endif
#if !defined(va_start) || !defined(va_arg) || !defined(va_end) || !defined(va_copy)
#error stdarg.h
#endif
#if !defined(setjmp) && (!defined(__APPLE__) || defined(__cx__)) /* the header of Apple has a function only */
#error setjmp.h
#endif
#if !defined(EDOM) || !defined(ERANGE) || !defined(EILSEQ) || EDOM <= 0 || ERANGE == EDOM || ENOENT != 2
#error errno.h
#endif
#ifndef NULL
#define NULL ((void *)8)
#endif

static int undone = 0;
#undef NULL
#ifndef NULL
#define NULL 0
static int renewed = 1;
#endif
#undef EOF
#ifdef EOF
#error EOF is undefined
#endif
#define EOF (-5)

static int sum(int n, ...) {
    va_list ap;
    int s = 0;
    va_start(ap, n);
    while (n-- > 0) s += va_arg(ap, int);
    va_end(ap);
    return s;
}

int main(void) {
    const char *none = NULL;
#ifdef errno
    errno = ERANGE;
    undone = errno == ERANGE;
    errno = 0;
#endif
    fprintf(stdout, "%d %d %d %d %d %d\n", none == NULL, header_errno, undone, renewed, EOF, sum(3, 1, 2, 3));
    return 0;
}
