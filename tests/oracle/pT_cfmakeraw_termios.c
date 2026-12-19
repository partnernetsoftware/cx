#define _DEFAULT_SOURCE
#define _BSD_SOURCE
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
int main(void) {
    puts("win=skip");
    return 0;
}
#else
#include <termios.h>
#ifndef VMIN
#ifdef __APPLE__
#define VMIN 16
#define VTIME 17
#else
#define VMIN 6
#define VTIME 5
#endif
#endif
int main(void) {
    struct termios t0, t1;
    memset(&t0, 0, sizeof t0);
    memset(&t1, 0xff, sizeof t1);
    cfmakeraw(&t0);
    cfmakeraw(&t1);
    printf("z: i=%lx o=%lx c=%lx l=%lx vmin=%u vtime=%u\n",
           (unsigned long)t0.c_iflag, (unsigned long)t0.c_oflag,
           (unsigned long)t0.c_cflag, (unsigned long)t0.c_lflag,
           (unsigned)t0.c_cc[VMIN], (unsigned)t0.c_cc[VTIME]);
    printf("f: i=%lx o=%lx c=%lx l=%lx vmin=%u vtime=%u\n",
           (unsigned long)t1.c_iflag, (unsigned long)t1.c_oflag,
           (unsigned long)t1.c_cflag, (unsigned long)t1.c_lflag,
           (unsigned)t1.c_cc[VMIN], (unsigned)t1.c_cc[VTIME]);
    return 0;
}
#endif
