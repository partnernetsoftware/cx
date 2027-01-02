/* A child per zero divisor: distinguish the specified fault from a returned value,
 * an ordinary exit, or an unrelated crash. The parent keeps running every case. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
long long _spawnv(int mode, const char *file, char **argv);
#else
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#endif

#define ZERO_CASE(T, first, value) \
    case first:     { volatile T n = value; return n / zero; } \
    case first + 1: { volatile T n = value; return n % zero; } \
    case first + 2: { volatile T n = value; return n /= zero; } \
    case first + 3: { volatile T n = value; return n %= zero; } \
    case first + 4: { volatile T n = value; return n / (T)0; } \
    case first + 5: { volatile T n = value; return n % (T)0; } \
    case first + 6: { volatile T n = value; return n /= (T)0; } \
    case first + 7: { volatile T n = value; return n %= (T)0; }

static int divide(int form) {
    /* Use the same width and signedness for both operands of each operation. */
    switch (form >> 3) {
    case 0: { volatile int zero = 0; switch (form) { ZERO_CASE(int, 0, -37) } break; }
    case 1: { volatile unsigned int zero = 0; switch (form) { ZERO_CASE(unsigned int, 8, 0xf1234567u) } break; }
    case 2: { volatile long long zero = 0; switch (form) { ZERO_CASE(long long, 16, -0x123456789LL) } break; }
    case 3: { volatile unsigned long long zero = 0; switch (form) { ZERO_CASE(unsigned long long, 24, 0xf123456789abcdefULL) } break; }
    }
    return 99;
}

#ifndef _WIN32
static void caught(int sig) { _exit(sig == SIGFPE ? 91 : 92); }
#endif

int main(int argc, char **argv) {
    if (argc == 3 && !strcmp(argv[1], "child")) return divide(atoi(argv[2]));
    int only = -1;
    if (argc == 2 && !strcmp(argv[1], "runtime")) only = 0;
    else if (argc == 2 && !strcmp(argv[1], "literal")) only = 1;
    else if (argc != 1) return 2;
    for (int form = 0; form < 32; form++) {
        if (only >= 0 && only != ((form >> 2) & 1)) continue;
#ifdef _WIN32
        char number[4];
        snprintf(number, sizeof number, "%d", form);
        char *child[] = {argv[0], "child", number, 0};
        unsigned int status = (unsigned int)_spawnv(0, argv[0], child);
        if (status == 0xc0000094u) continue; /* STATUS_INTEGER_DIVIDE_BY_ZERO */
        printf("div-zero FAIL form=%d status=%08x\n", form, status);
        return 1;
#else
        /* The default action may invoke a system crash reporter. Check one
         * default exit for each type and divisor form, and signal delivery
         * through the handler for every operation. */
        int modes = 2;
#ifdef __linux__
        if (form == 0 || form == 4) modes = 4; /* Ignore and mask an otherwise fatal synchronous fault. */
#endif
        for (int handle = (form & 3) != 0; handle < modes; handle++) {
            int status = 0;
            pid_t child = fork();
            if (!child) {
                if (signal(SIGFPE, handle == 2 ? SIG_IGN : handle ? caught : SIG_DFL) == SIG_ERR) _exit(98);
#ifdef __linux__
                if (handle == 3) {
                    sigset_t mask;
                    if (sigemptyset(&mask) || sigaddset(&mask, SIGFPE) || sigprocmask(SIG_BLOCK, &mask, 0)) _exit(97);
                }
#endif
                _exit(divide(form));
            }
            if (child > 0 && waitpid(child, &status, 0) == child &&
                (handle == 1 ? WIFEXITED(status) && WEXITSTATUS(status) == 91
                             : WIFSIGNALED(status) && WTERMSIG(status) == SIGFPE)) continue;
            printf("div-zero FAIL form=%d handler=%d status=%x\n", form, handle, status);
            return 1;
        }
#endif
    }
    puts("div-zero PASS");
    return 0;
}
