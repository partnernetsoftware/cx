#include <stdio.h>
#ifdef _WIN32
#ifdef __UNISA__
int __cx_win_spawn_suspend(char *cmd, void *startup, void *process);
unsigned int ResumeThread(void *thread);
unsigned int WaitForSingleObject(void *process, unsigned int ms);
int TerminateProcess(void *process, unsigned int code);
int GetExitCodeProcess(void *process, unsigned int *code);
int CloseHandle(void *handle);
#define WIN_PROCESS void *
typedef unsigned int WinExitCode;
#else
#include <windows.h>
#define WIN_PROCESS HANDLE
typedef DWORD WinExitCode;
#endif

static int run(char *cmd, int terminate) {
#ifdef __UNISA__
    unsigned long long startup[13] = {104};
    unsigned long long process[3] = {0};
    if (!__cx_win_spawn_suspend(cmd, startup, process)) return -1;
    WIN_PROCESS child = (void *)process[0];
    WIN_PROCESS thread = (void *)process[1];
#else
    STARTUPINFOA startup = {0};
    PROCESS_INFORMATION process;
    startup.cb = sizeof startup;
    if (!CreateProcessA(0, cmd, 0, 0, 0, CREATE_SUSPENDED, 0, 0, &startup, &process)) return -1;
    WIN_PROCESS child = process.hProcess;
    WIN_PROCESS thread = process.hThread;
#endif
    /* Windows has no POSIX wait signal status: terminate a suspended child. */
    int ok = terminate ? TerminateProcess(child, 128) : ResumeThread(thread) == 1;
    WinExitCode code = 0;
    if (!ok || WaitForSingleObject(child, 5000) != 0 || !GetExitCodeProcess(child, &code)) {
        TerminateProcess(child, 128);
        code = (WinExitCode)-1;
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
