/* Every function of Windows with a result narrower than 64 bits that Tape can import is called here, and its result is
 * looked at in 64 bits: an int is its own low half with the sign, an unsigned the same with zeros.  The calls are chosen
 * to fail without harm, many with -1.  tools/check-win-host-calls.cx requires a call of each name of its tables.  After
 * them: imports that only this program declares, and pointers to one.  A function of the C library that brings its own
 * strncmp may not be used here. */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

typedef void *H;
int AssignProcessToJobObject(H, H); int CloseHandle(H); int CreateHardLinkA(const char *, const char *, void *);
int CreateProcessA(const char *, char *, void *, void *, int, unsigned, void *, const char *, void *, void *);
int FindClose(H); H FindFirstFileA(const char *, void *); int FindNextFileA(H, void *); int FlushInstructionCache(H, const void *, unsigned long long);
unsigned GetCurrentProcessId(void); unsigned GetEnvironmentVariableA(const char *, char *, unsigned);
int GetExitCodeProcess(H, unsigned *); unsigned GetFileAttributesA(const char *); int GetFileInformationByHandle(H, void *);
int GetFileInformationByHandleEx(H, int, void *, unsigned); unsigned GetFinalPathNameByHandleW(H, unsigned short *, unsigned, unsigned);
unsigned GetLastError(void); unsigned GetModuleFileNameA(H, char *, unsigned);
int GetVolumeInformationByHandleW(H, unsigned short *, unsigned, unsigned *, unsigned *, unsigned *, unsigned short *, unsigned);
H GetProcessHeap(void); H GetCurrentProcess(void); int HeapFree(H, unsigned, void *); int MoveFileExA(const char *, const char *, unsigned);
int MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);
int QueryPerformanceCounter(long long *); int QueryPerformanceFrequency(long long *); unsigned ResumeThread(H);
int SetEnvironmentVariableA(const char *, const char *); int SetFileInformationByHandle(H, int, void *, unsigned);
int SetThreadStackGuarantee(unsigned *); int TerminateJobObject(H, unsigned); int TerminateProcess(H, unsigned);
unsigned WaitForSingleObject(H, unsigned);
int WideCharToMultiByte(unsigned, unsigned, const unsigned short *, int, char *, int, const char *, int *);
int DeleteFileW(const unsigned short *); int MoveFileExW(const unsigned short *, const unsigned short *, unsigned); int FreeLibrary(H);
H LoadLibraryA(const char *); void *GetProcAddress(H, const char *);
int _close(int); int _commit(int); int _configure_narrow_argv(int); int _open_osfhandle(long long, int); int _read(int, void *, unsigned);
int _set_fmode(int); int _setmode(int, int); int _write(int, const void *, unsigned);
int _wopen(const unsigned short *, int, ...); int _chsize_s(int, long long); int _wrmdir(const unsigned short *);
int _isatty(int); int _open(const char *, int, int); int _chdir(const char *); int _access(const char *, int); int _chmod(const char *, int);
int _mkdir(const char *); int _rmdir(const char *); int _unlink(const char *); int _stat64(const char *, void *); int _fstat64(int, void *);
int _fileno(void *); int _pclose(void *); int _initialize_narrow_environment(void); int _putenv_s(const char *, const char *);
/* of this program only */
int MulDiv(int, int, int); int lstrcmpA(const char *, const char *); unsigned GetTickCount(void);
unsigned short AddAtomA(const char *); unsigned char CreateSymbolicLinkA(const char *, const char *, unsigned);
int CompareStringA(unsigned, unsigned, const char *, int, const char *, int);
typedef int (__attribute__((ms_abi)) *MulDivP)(int, int, int);
struct Table { int pad; MulDivP f; };

static int fails, checks;
static void look(const char *name, long long value, long long want) {
    checks++;
    if (value != want) { fails++; printf("%s: %lld, not %lld\n", name, value, want); }
}
/* no cast at the call: the conversion of a cast would extend the value once more */
#define INT(call) do { long long v = call; look(#call, v, (int)v); } while (0)
#define UNSIGNED(call) do { long long v = call; look(#call, v, (unsigned)v); } while (0)
#define IS(call, want) do { long long v = call; look(#call, v, want); } while (0)
#define BELOW(call) do { long long v = call; checks++; if (v >= 0 || !(call < 0)) { fails++; puts(#call " is not below zero"); } } while (0)

int main(int argc, char **argv) {
    static char text[1024];
    static unsigned short wide[1024], none[] = {'?', '/', '?', 0};
    static long long block[64];
    unsigned part[4] = {0, 0, 0, 0};
    long long count = 0;
    (void)argv;
    IS(_close(999), -1);
    IS(_commit(999), -1);
    IS(_read(999, text, 1), -1);
    IS(_write(999, text, 1), -1);
    IS(_setmode(999, 0x8000), -1);
    IS(_open_osfhandle(-1, 0), -1);
    IS(_wopen(none, 0), -1);
    IS(_wrmdir(none), -1);
    IS(_isatty(999), 0);
    IS(_open("?/?", 0, 0), -1);
    IS(_chdir("?/?"), -1);
    IS(_access("?/?", 0), -1);
    IS(_chmod("?/?", 0400), -1);
    IS(_mkdir("?/?"), -1);
    IS(_rmdir("?/?"), -1);
    IS(_unlink("?/?"), -1);
    IS(_stat64("?/?", block), -1);
    IS(_fstat64(999, block), -1);
    IS(_fileno(0), -1);
    IS(_pclose(0), -1);
    IS(_initialize_narrow_environment(), 0);
    IS(_putenv_s("CX_NARROW", "1"), 0);
    INT(_chsize_s(999, 0));
    INT(_set_fmode(0x8000));
    INT(_configure_narrow_argv(1));
    BELOW(strncmp(argc ? "a" : "b", "b", 1));
    UNSIGNED(GetFileAttributesA("?/?"));
    IS(GetFileAttributesA("?/?"), 4294967295LL);
    IS(WaitForSingleObject(0, 0), 4294967295LL);
    IS(ResumeThread(0), 4294967295LL);
    IS(AssignProcessToJobObject(0, 0), 0);
    IS(CloseHandle(0), 0);
    IS(CreateHardLinkA("?/?", "?/?", 0), 0);
    strcpy(text, "?/?");
    *(unsigned *)block = 104;
    IS(CreateProcessA(0, text, 0, 0, 0, 0, 0, 0, block, block + 20), 0);
    IS(FindClose(0), 0);
    if (!GetModuleFileNameA(0, text, 1000)) puts("no name of the program"), fails++;
    H one = FindFirstFileA(text, block); /* this file only; FindNextFileA reads through its handle and faults for 0 */
    if (one == (H)-1LL) puts("the program is not found"), fails++;
    else { IS(FindNextFileA(one, block), 0); IS(FindClose(one), 1); }
    INT(FlushInstructionCache(GetCurrentProcess(), 0, 0));
    UNSIGNED(GetCurrentProcessId());
    IS(GetEnvironmentVariableA("CX_NO_SUCH_NAME", text, 8), 0);
    IS(GetExitCodeProcess(0, part), 0);
    IS(GetFileInformationByHandle(0, block), 0);
    IS(GetFileInformationByHandleEx(0, 0, block, 40), 0);
    IS(GetFinalPathNameByHandleW(0, wide, 8, 0), 0);
    UNSIGNED(GetLastError());
    UNSIGNED(GetModuleFileNameA(0, text, 1000));
    static unsigned serial; /* with nothing to write it answers 1 for any handle; the number of a volume needs a handle that is one */
    IS(GetVolumeInformationByHandleW((H)-1LL, 0, 0, &serial, 0, 0, 0, 0), 0);
    INT(HeapFree(GetProcessHeap(), 0, 0));
    IS(MoveFileExA("?/?", "?/?", 0), 0);
    IS(MultiByteToWideChar(65001, 0, "ab", -1, wide, 1000), 3);
    INT(QueryPerformanceCounter(&count));
    INT(QueryPerformanceFrequency(&count));
    INT(SetEnvironmentVariableA("CX_NARROW", "1"));
    IS(SetFileInformationByHandle(0, 4, block, 4), 0);
    INT(SetThreadStackGuarantee(part));
    IS(TerminateJobObject(0, 0), 0);
    IS(TerminateProcess(0, 0), 0);
    IS(WideCharToMultiByte(65001, 0, wide, -1, text, 1000, 0, 0), 3);
    IS(DeleteFileW(none), 0);
    IS(MoveFileExW(none, none, 0), 0);
    IS(FreeLibrary(0), 0);

    IS(MulDiv(-6, 1, 2), -3);
    BELOW(lstrcmpA("a", "b"));
    UNSIGNED(GetTickCount());
    { long long v = AddAtomA("cx-narrow"); look("AddAtomA", v, (unsigned short)v); }
    { long long v = CreateSymbolicLinkA("?/?", "?/?", 0); look("CreateSymbolicLinkA", v, (unsigned char)v); }
    IS(CompareStringA(0x7f, 0, "a", -1, "b", -1), 1);
    MulDivP direct = (MulDivP)GetProcAddress(LoadLibraryA("kernel32.dll"), "MulDiv");
    struct Table table = {0, direct};
    IS(direct(-6, 1, 2), -3);
    IS(table.f(-6, 1, 2), -3);

    printf("WIN_NARROW_VALUES %s checks=%d\n", fails ? "FAIL" : "PASS", checks);
    return fails != 0;
}
