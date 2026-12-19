#include <stdio.h>
#ifdef _WIN32
#include <stddef.h>
/* kernel32 calls declared here instead of <windows.h>: the reference cc build of this case
   must stay well inside the oracle's 10 s step on a hosted Windows runner, and parsing
   <windows.h> is the slow part of that build. x64 has one calling convention,
   and DWORD and BOOL are 32-bit, so these match the SDK declarations. */

/* STARTUPINFOA and PROCESS_INFORMATION as in the Windows SDK (processthreadsapi.h), 64-bit;
   the asserts pin the documented size and field offsets at compile time. */
typedef struct {
    unsigned int cb;
    char *lpReserved, *lpDesktop, *lpTitle;
    unsigned int dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags;
    unsigned short wShowWindow, cbReserved2;
    unsigned char *lpReserved2;
    void *hStdInput, *hStdOutput, *hStdError;
} WinStartupA;
typedef struct {
    void *hProcess, *hThread;
    unsigned int dwProcessId, dwThreadId;
} WinProcessInfo;
typedef char win_startup_size[sizeof(WinStartupA) == 104 ? 1 : -1];
typedef char win_startup_cb[offsetof(WinStartupA, cb) == 0 ? 1 : -1];
typedef char win_startup_flags[offsetof(WinStartupA, dwFlags) == 60 ? 1 : -1];
typedef char win_startup_show[offsetof(WinStartupA, wShowWindow) == 64 ? 1 : -1];
typedef char win_startup_stdin[offsetof(WinStartupA, hStdInput) == 80 ? 1 : -1];
typedef char win_startup_stdout[offsetof(WinStartupA, hStdOutput) == 88 ? 1 : -1];
typedef char win_startup_stderr[offsetof(WinStartupA, hStdError) == 96 ? 1 : -1];
typedef char win_process_size[sizeof(WinProcessInfo) == 24 ? 1 : -1];
typedef char win_process_thread[offsetof(WinProcessInfo, hThread) == 8 ? 1 : -1];
typedef char win_process_pid[offsetof(WinProcessInfo, dwProcessId) == 16 ? 1 : -1];
typedef char win_process_tid[offsetof(WinProcessInfo, dwThreadId) == 20 ? 1 : -1];

unsigned int ResumeThread(void *thread);
unsigned int WaitForSingleObject(void *process, unsigned int ms);
int TerminateProcess(void *process, unsigned int code);
int GetExitCodeProcess(void *process, unsigned int *code);
int CloseHandle(void *handle);
#ifdef __UNISA__
int __cxrt_win_spawn_suspend(char *cmd, void *startup, void *process);
#else
int CreateProcessA(const char *app, char *cmd, void *pattr, void *tattr, int inherit,
                   unsigned int flags, void *env, const char *dir, WinStartupA *startup,
                   WinProcessInfo *process);
#endif

static int run(char *cmd, int terminate) {
    WinStartupA startup = {0};
    WinProcessInfo process = {0};
    startup.cb = sizeof startup;
#ifdef __UNISA__
    if (!__cxrt_win_spawn_suspend(cmd, &startup, &process)) return -1;
#else
    if (!CreateProcessA(0, cmd, 0, 0, 0, 0x4 /* CREATE_SUSPENDED */, 0, 0, &startup, &process)) return -1;
#endif
    void *child = process.hProcess;
    void *thread = process.hThread;
    /* Windows has no POSIX wait signal status: terminate a suspended child. */
    int ok = terminate ? TerminateProcess(child, 128) : ResumeThread(thread) == 1;
    unsigned int code = 0;
    if (!ok || WaitForSingleObject(child, 5000) != 0 || !GetExitCodeProcess(child, &code)) {
        TerminateProcess(child, 128);
        code = (unsigned int)-1;
    }
    CloseHandle(thread);
    CloseHandle(child);
    return (int)code;
}
#else
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

static int run(int code) {
    int st = 0;
    pid_t pid = fork();
    if (pid < 0) return -1;
    if (pid == 0) {
        if (code == 128) kill(getpid(), SIGKILL);
        if (code == 127) {
            char *av[2];
            av[0] = "/dev/null/cx-oracle-missing";
            av[1] = 0;
            execv(av[0], av);
            _exit(127);
        }
        _exit(code);
    }
    if (waitpid(pid, &st, 0) != pid) return -1;
    if (WIFEXITED(st)) return WEXITSTATUS(st);
    if (WIFSIGNALED(st) && WTERMSIG(st) == SIGKILL) return 128;
    return -1;
}
#endif

int main(void) {
#ifdef _WIN32
    char a[] = "cmd.exe /d /c exit 0";
    char b[] = "cmd.exe /d /c exit 1";
    char c[] = "cmd.exe /d /c exit 3";
    char d[] = "cmd.exe /d /c exit 127";
    char e[] = "cmd.exe /d /c exit 0";
    int zero = run(a, 0), one = run(b, 0), three = run(c, 0);
    int missing = run(d, 0), terminated = run(e, 1);
#else
    int zero = run(0), one = run(1), three = run(3);
    int missing = run(127), terminated = run(128);
#endif
    printf("exit=%d,%d,%d,%d terminated=%d\n", zero, one, three, missing, terminated);
    return zero != 0 || one != 1 || three != 3 || missing != 127 || terminated != 128;
}
