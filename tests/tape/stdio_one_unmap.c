/* The memory of one call of fprintf, which holds fields that do not fit the frame, is mapped once and given back once, also
 * when a character that is none ends the call. A second munmap of the address could take what another thread mapped
 * there. x86_64 Linux: the parent counts the system calls of the child. */
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <wchar.h>

enum { SYS_PTRACE = 101, TRACEME = 0, CONT = 7, GETREGS = 12, SYSCALL = 24, AX = 10, ORIG_AX = 15, DI = 14, MMAP = 9, MUNMAP = 11 };

static int cases, bad;

static void want(int line, long got, long expected) {
    cases++;
    if (got == expected) return;
    bad++;
    printf("STDIO_ONE_UNMAP FAIL line=%d %ld want %ld\n", line, got, expected);
}

/* TEXT ends the call; RESULT is that of fprintf. */
static void one(int line, const wchar_t *text, int result) {
    static char wide[3001];
    memset(wide, 'x', sizeof wide - 1);
    FILE *f = fopen("/dev/null", "w");
    if (!f) { want(line, 0, 1); return; }
    fflush(stdout);
    pid_t pid = fork();
    if (!pid) {
        __syscall6(SYS_PTRACE, TRACEME, 0, 0, 0, 0, 0);
        kill(getpid(), SIGSTOP);
        int n = fprintf(f, "%s%ls", wide, text);
        kill(getpid(), SIGSTOP);
        _exit(n == result ? 0 : 1);
    }
    long regs[32], address = 0, maps = 0, unmaps = 0, others = 0;
    int status = 0, inside = 0, stops = 0;
    waitpid(pid, &status, 0);
    while (WIFSTOPPED(status)) {
        if (WSTOPSIG(status) == SIGSTOP) {
            if (++stops == 2) { __syscall6(SYS_PTRACE, CONT, (long)pid, 0, 0, 0, 0); waitpid(pid, &status, 0); break; }
        } else if (WSTOPSIG(status) == SIGTRAP) {
            __syscall6(SYS_PTRACE, GETREGS, (long)pid, 0, (long)regs, 0, 0);
            inside = !inside;
            if (!inside && regs[ORIG_AX] == MMAP) { maps++; address = regs[AX]; }
            if (inside && regs[ORIG_AX] == MUNMAP) { if (regs[DI] == address) unmaps++; else others++; }
        }
        __syscall6(SYS_PTRACE, SYSCALL, (long)pid, 0, 0, 0, 0);
        waitpid(pid, &status, 0);
    }
    fclose(f);
    want(line, WIFEXITED(status) ? WEXITSTATUS(status) : -1, 0);
    want(line, maps, 1);
    want(line, unmaps, 1);
    want(line, others, 0);
}

int main(void) {
    static const wchar_t good[] = L"yz", broken[] = {L'y', 0xdfff, 0};
    one(__LINE__, good, 3002);
    one(__LINE__, broken, -1);
    printf("STDIO_ONE_UNMAP %s cases=%d bad=%d\n", bad ? "FAIL" : "PASS", cases, bad);
    return bad != 0;
}
