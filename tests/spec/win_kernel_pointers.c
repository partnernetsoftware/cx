#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
/* Functions of the CRT and kernel32 that the default back end imports, called by name and through a pointer.  Every
   file is in the directory given as the first argument.  Prints a line for each difference; the exit status counts them. */
void *GetProcessHeap(void);
void *HeapAlloc(void *, unsigned, size_t);
void *HeapReAlloc(void *, unsigned, void *, size_t);
int HeapFree(void *, unsigned, void *);
char *_fullpath(char *, const char *, size_t);
int MultiByteToWideChar(unsigned, unsigned, const char *, int, unsigned short *, int);
void *CreateFileW(const unsigned short *, unsigned, unsigned, void *, unsigned, unsigned, void *);
int CloseHandle(void *);
int MoveFileExA(const char *, const char *, unsigned);
int CreateHardLinkA(const char *, const char *, void *);
unsigned GetModuleFileNameA(void *, char *, unsigned);
unsigned GetFinalPathNameByHandleW(void *, unsigned short *, unsigned, unsigned);
int GetFileInformationByHandleEx(void *, int, void *, unsigned);
int SetFileInformationByHandle(void *, int, void *, unsigned);
int GetVolumeInformationByHandleW(void *, unsigned short *, unsigned, unsigned *, unsigned *, unsigned *, unsigned short *, unsigned);
unsigned GetFileAttributesA(const char *);
void *LoadLibraryA(const char *);
void *GetProcAddress(void *, const char *);
long long _spawnv(int, const char *, char **);
typedef ssize_t (*Write)(int, const void *, size_t);
typedef ssize_t (*Read)(int, void *, size_t);
typedef int (*Flush)(void *, const void *, size_t);
typedef void *(*Reserve)(void *, size_t, unsigned, unsigned);
typedef int (*Convert)(unsigned, unsigned, const char *, int, unsigned short *, int);
typedef void *(*File)(const unsigned short *, unsigned, unsigned, void *, unsigned, unsigned, void *);
typedef int (*Volume)(void *, unsigned short *, unsigned, unsigned *, unsigned *, unsigned *, unsigned short *, unsigned);
/* Pointers to functions of 0, 1, 3, 4, 6, 7 and 8 arguments. */
struct system { void *(*heap)(void); int (*shut)(void *); void *(*alloc)(void *, unsigned, size_t);
    void *(*again)(void *, unsigned, void *, size_t); Convert convert; File file; Volume volume; };
static int bad;
static void same(const char *what, long long got, long long want) {
    if (got != want) { printf("%s: %lld, not %lld\n", what, got, want); bad++; }
}
static char a[256], b[256], text[256];
static unsigned short wide[300], wide2[300];
/* call(f, fd, bytes, count) returns f(fd, bytes, count) and call(f, fd, room, count) the same for read: machine code that
   passes and takes every argument as Windows does, so f is called as a function of a system library would call it. */
typedef long long (*Call_write)(Write, int, const void *, size_t);
typedef long long (*Call_read)(Read, int, void *, size_t);
#if defined(__aarch64__)
static const unsigned code[] = {0xaa0003f0u, 0xaa0103e0u, 0xaa0203e1u, 0xaa0303e2u, 0xd61f0200u}; /* x16 = f; shift; br x16 */
#else
static const unsigned char code[] = {
    0x48, 0x83, 0xec, 0x28,             /* sub rsp, 40 */
    0x48, 0x89, 0xc8, 0x89, 0xd1,       /* mov rax, rcx; mov ecx, edx */
    0x4c, 0x89, 0xc2, 0x4d, 0x89, 0xc8, /* mov rdx, r8; mov r8, r9 */
    0xff, 0xd0,                         /* call rax */
    0x48, 0x83, 0xc4, 0x28, 0xc3        /* add rsp, 40; ret */
};
#endif
static void called_by_windows_code(const char *path) {
    void *kernel = LoadLibraryA("kernel32.dll");
    Reserve reserve = (Reserve)GetProcAddress(kernel, "VirtualAlloc");
    Flush flush = (Flush)GetProcAddress(kernel, "FlushInstructionCache");
    void *helper = reserve(0, 4096, 0x3000, 0x40); /* commit, execute-read-write */
    same("VirtualAlloc", helper != 0, 1);
    if (!helper) return;
    memcpy(helper, code, sizeof code);
    same("FlushInstructionCache", flush((void *)-1LL, helper, sizeof code) != 0, 1);
    char room[32];
    memset(room, '#', sizeof room);
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600);
    same("write called by Windows code", ((Call_write)helper)(write, fd, "abcdefg", 7), 7);
    same("bytes written", (long long)lseek(fd, 0, SEEK_END), 7);
    lseek(fd, 1, SEEK_SET);
    same("read called by Windows code", ((Call_read)helper)(read, fd, room + 8, 5), 5);
    for (int i = 0; i < 32; i++) same("bytes read", room[i], i >= 8 && i < 13 ? "bcdef"[i - 8] : '#');
    close(fd);
    unlink(path);
}
static int converted(Convert convert, const char *from) { return convert(65001, 0, from, -1, wide, 300); }
static void *opened(File file) { return file(wide, 0x80000000u, 7, 0, 3, 0x02000000u, 0); }
static int described(Volume volume, void *h, unsigned *serial, unsigned *parts, unsigned *flags) {
    return volume(h, wide2, 260, serial, parts, flags, wide2 + 270, 30);
}
/* The same calls through members, and through pointers that are arguments. */
static void passed(const struct system *s, const char *path) {
    unsigned serial = 0, parts = 0, flags = 0, serial2 = 1, parts2 = 1, flags2 = 1;
    int n = converted(s->convert, path);
    same("passed MultiByteToWideChar", n, (long long)strlen(path) + 1);
    same("member MultiByteToWideChar", s->convert(65001, 0, path, -1, wide2, 300), n);
    same("member MultiByteToWideChar text", memcmp(wide, wide2, 2 * (size_t)n), 0);
    void *h = opened(s->file), *h2 = s->file(wide, 0x80000000u, 7, 0, 3, 0x02000000u, 0);
    same("passed CreateFileW", h != (void *)-1LL && h != 0, 1);
    same("member CreateFileW", h2 != (void *)-1LL && h2 != 0 && h2 != h, 1);
    same("passed GetVolumeInformationByHandleW", described(s->volume, h, &serial, &parts, &flags) != 0, 1);
    same("member GetVolumeInformationByHandleW", s->volume(h2, wide2, 260, &serial2, &parts2, &flags2, wide2 + 270, 30) != 0, 1);
    same("volume", serial == serial2 && parts == parts2 && flags == flags2, 1);
    same("member CloseHandle", s->shut(h) != 0 && s->shut(h2) != 0, 1);
    char *m = s->alloc(s->heap(), 8, 100);
    same("member HeapAlloc", m != 0 && m[99] == 0, 1);
    m[99] = 6;
    m = s->again(s->heap(), 8, m, 9000);
    same("member HeapReAlloc", m != 0 && m[99] == 6 && m[8999] == 0, 1);
    HeapFree(s->heap(), 0, m);
}
int main(int argc, char **argv) {
    if (argc > 2) return 7;
    char *dir = argv[1];
    void *(*heap)(void) = GetProcessHeap;
    void *(*alloc)(void *, unsigned, size_t) = HeapAlloc;
    void *(*again)(void *, unsigned, void *, size_t) = HeapReAlloc;
    int (*release)(void *, unsigned, void *) = HeapFree;
    same("GetProcessHeap", heap() == GetProcessHeap(), 1);
    char *m = alloc(heap(), 8, 40000);
    int z = 0;
    for (int i = 0; m && i < 40000; i++) z |= m[i];
    same("HeapAlloc", m != 0 && z == 0, 1);
    memset(m, 5, 40000);
    m = again(heap(), 8, m, 80000);
    same("HeapReAlloc", m && m[39999] == 5 && m[79999] == 0, 1);
    same("HeapFree", release(heap(), 0, m) != 0, 1);
    char *(*full)(char *, const char *, size_t) = _fullpath;
    same("_fullpath", full(a, ".", 256) == a && _fullpath(b, ".", 256) && !strcmp(a, b), 1);
    same("_fullpath short", full(a, dir, 2) == 0, 1);
    snprintf(a, sizeof a, "%s/k1.bin", dir);
    snprintf(b, sizeof b, "%s/k2.bin", dir);
    int fd = open(a, O_RDWR | O_CREAT | O_TRUNC, 0600);
    write(fd, "abcdefgh", 8);
    close(fd);
    int (*convert)(unsigned, unsigned, const char *, int, unsigned short *, int) = MultiByteToWideChar;
    int n = convert(65001, 0, a, -1, wide, 300);
    same("MultiByteToWideChar", n, (long long)strlen(a) + 1);
    same("MultiByteToWideChar text", wide[n - 5] == '.' && wide[n - 1] == 0, 1);
    void *(*file)(const unsigned short *, unsigned, unsigned, void *, unsigned, unsigned, void *) = CreateFileW;
    void *h = file(wide, 0xc0010000u, 7, 0, 3, 0x02000000u, 0);
    same("CreateFileW", h != (void *)-1LL && h != 0, 1);
    unsigned (*final)(void *, unsigned short *, unsigned, unsigned) = GetFinalPathNameByHandleW;
    unsigned got = final(h, wide, 300, 0), want = GetFinalPathNameByHandleW(h, wide2, 300, 0);
    same("GetFinalPathNameByHandleW", got, want);
    same("GetFinalPathNameByHandleW text", memcmp(wide, wide2, 2 * want), 0);
    long long info[8] = {0}, info2[8] = {0};
    int (*query)(void *, int, void *, unsigned) = GetFileInformationByHandleEx;
    same("GetFileInformationByHandleEx", query(h, 1, info, 24), GetFileInformationByHandleEx(h, 1, info2, 24));
    same("GetFileInformationByHandleEx size", info[1], 8);
    unsigned serial = 0, parts = 0, flags = 0, serial2 = 1, parts2 = 1, flags2 = 1;
    int (*volume)(void *, unsigned short *, unsigned, unsigned *, unsigned *, unsigned *, unsigned short *, unsigned) = GetVolumeInformationByHandleW;
    same("GetVolumeInformationByHandleW", volume(h, wide, 260, &serial, &parts, &flags, wide2, 260) != 0, 1);
    GetVolumeInformationByHandleW(h, wide, 260, &serial2, &parts2, &flags2, wide2, 260);
    same("GetVolumeInformationByHandleW serial", serial == serial2 && parts == parts2 && flags == flags2, 1);
    long long end = 3;
    int (*set)(void *, int, void *, unsigned) = SetFileInformationByHandle;
    same("SetFileInformationByHandle", set(h, 6, &end, 8) != 0, 1);
    int (*shut)(void *) = CloseHandle;
    same("CloseHandle", shut(h) != 0, 1);
    struct system calls = {GetProcessHeap, CloseHandle, HeapAlloc, HeapReAlloc, MultiByteToWideChar, CreateFileW, GetVolumeInformationByHandleW};
    passed(&calls, a);
    int (*move)(const char *, const char *, unsigned) = MoveFileExA;
    fd = open(b, O_RDWR | O_CREAT | O_TRUNC, 0600);
    close(fd);
    same("MoveFileExA over a file", move(a, b, 0), 0);
    same("MoveFileExA", move(a, b, 1) != 0, 1);
    int (*link_to)(const char *, const char *, void *) = CreateHardLinkA;
    same("CreateHardLinkA", link_to(a, b, 0) != 0, 1);
    fd = open(a, O_RDONLY);
    same("size", (long long)lseek(fd, 0, SEEK_END), 3);
    close(fd);
    unlink(a);
    unlink(b);
    called_by_windows_code(a);
    unsigned (*self)(void *, char *, unsigned) = GetModuleFileNameA;
    n = (int)self(0, text, 256);
    same("GetModuleFileNameA", n, GetModuleFileNameA(0, b, 256));
    char *av[4];
    av[0] = "child"; av[1] = "x"; av[2] = "y"; av[3] = 0;
    long long (*start)(int, const char *, char **) = _spawnv;
    same("_spawnv", start(0, text, av), 7);
    if (!bad) puts("import function pointers: 0 wrong");
    return bad;
}
