/* Native-only driver. Build with cx, then:
 * atomic-stress-host WORKER TARGET default|tape
 * WORKER is an AOT executable built from atomic-stress.c by the fresh cx.
 * Never compile that translation unit into the host. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <stdint.h>
#ifdef _WIN32
#include <windows.h>
/* cx provides the calling convention but not the Windows SDK records.
 * All Windows targets here have 64-bit handles and 32-bit DWORDs. */
typedef void *HANDLE;
typedef unsigned int DWORD;
typedef struct { DWORD length; void *descriptor; int inherit; } SECURITY_ATTRIBUTES;
typedef struct { DWORD cb; DWORD fields[25]; } STARTUPINFOA;
typedef struct { HANDLE hProcess, hThread; DWORD pid, tid; } PROCESS_INFORMATION;
typedef struct { uint64_t QuadPart; } LARGE_INTEGER;
_Static_assert(sizeof(SECURITY_ATTRIBUTES) == 24 && sizeof(STARTUPINFOA) == 104 &&
               sizeof(PROCESS_INFORMATION) == 24 && sizeof(LARGE_INTEGER) == 8, "Win64 records");
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#define TRUE 1
#define FALSE 0
#define WAIT_OBJECT_0 0
#define WAIT_TIMEOUT 258
#define GENERIC_READ 0x80000000u
#define GENERIC_EXECUTE 0x20000000u
#define FILE_SHARE_READ 1
#define OPEN_EXISTING 3
#define PAGE_EXECUTE_READ 32
#define PAGE_READWRITE 4
#define FILE_MAP_WRITE 2
#define FILE_MAP_READ 4
#define FILE_MAP_EXECUTE 32

extern uint64_t GetTickCount64(void);
extern void Sleep(DWORD);

static HANDLE (WINAPI *CreateFileMappingA)(HANDLE, SECURITY_ATTRIBUTES *, DWORD, DWORD, DWORD, const char *);
static void *(WINAPI *MapViewOfFile)(HANDLE, DWORD, DWORD, DWORD, size_t);
static int (WINAPI *GetFileSizeEx)(HANDLE, LARGE_INTEGER *);

static int load_kernel(void) {
    HANDLE kernel = LoadLibraryA("kernel32.dll");
    if (!kernel) return 1;
    CreateFileMappingA = GetProcAddress(kernel, "CreateFileMappingA");
    MapViewOfFile = GetProcAddress(kernel, "MapViewOfFile");
    GetFileSizeEx = GetProcAddress(kernel, "GetFileSizeEx");
    return !CreateFileMappingA || !MapViewOfFile || !GetFileSizeEx;
}
#define NATIVE "win/" STRESS_ARCH
#define DELIVERY "crt-raise-sync"
/* The raw Tape PE sink uses a 4096-byte software frame at r7. On x64
 * that is also Win64 argument four (r9); the ARM bridge sets x26. */
_Alignas(64) static unsigned char frames[2][4096];
#define FRAME(handler) frames[handler]
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#define MH_MAGIC_64 0xfeedfacfu
#define LC_SEGMENT_64 25
struct mach_header_64 { unsigned magic, cpu, subtype, type, ncmds, bytes, flags, reserved; };
struct segment_command_64 {
    unsigned cmd, cmdsize;
    char segname[16];
    uint64_t vmaddr, vmsize, fileoff, filesize;
    unsigned maxprot, initprot, nsects, flags;
};
struct section_64 {
    char sectname[16], segname[16];
    uint64_t addr, size;
    unsigned offset, rest[7];
};
#define NATIVE "osx/" STRESS_ARCH
static void *darwin_got;
#define FRAME(handler) __atomic_load_n(&darwin_got, __ATOMIC_RELAXED)
#else
#define ELFMAG "\177ELF"
#define SELFMAG 4
#define PT_LOAD 1
#define PF_R 4
#define PF_W 2
#define PF_X 1
typedef struct {
    unsigned char e_ident[16];
    unsigned short type, machine;
    unsigned version;
    uint64_t entry, e_phoff, shoff;
    unsigned flags;
    unsigned short ehsize, phentsize, e_phnum, shentsize, shnum, shstrndx;
} Elf64_Ehdr;
typedef struct {
    unsigned p_type, p_flags;
    uint64_t p_offset, p_vaddr, paddr, p_filesz, p_memsz, align;
} Elf64_Phdr;
#define NATIVE "lnx/" STRESS_ARCH
#define FRAME(handler) NULL
#endif
#define DELIVERY "async-usr1"
#endif
#include "atomic-stress.h"
#include "atomic-stress-bridge.h"

/* Read only lock-free pointers in the signal trampoline. The actual
 * increments and fences are performed by the CX-compiled handler. */
static struct Stress *page;
static const unsigned char *entry;
_Static_assert(__atomic_always_lock_free(sizeof(void *), 0), "handler pointers");
static void dispatch(int sig) {
    (void)sig;
    stress_call(__atomic_load_n(&entry, __ATOMIC_RELAXED),
                __atomic_load_n(&page, __ATOMIC_RELAXED), HANDLER, FRAME(1));
}

static int participate(int id) {
    if (!id) {
#ifdef _WIN32
        /* cx has no Windows POSIX signal wrapper. Use the same CRT for
         * both operations so raise dispatches the registered handler. */
        void *crt = LoadLibraryA("ucrtbase.dll");
        if (!crt) return 3;
        typedef void (*Handler)(int);
        Handler (*install)(int, Handler) = GetProcAddress(crt, "signal");
        int (*deliver)(int) = GetProcAddress(crt, "raise");
        if (!install || !deliver || install(SIGTERM, dispatch) == SIG_ERR || deliver(SIGTERM)) return 3;
#else
        struct sigaction sa = {0};
        sa.sa_handler = dispatch;
        sigemptyset(&sa.sa_mask);
        if (sigaction(SIGUSR1, &sa, NULL)) return 3;
#endif
    }
    stress_call(entry, page, id, FRAME(0));
    return page->done[id] == 1 ? 0 : 4;
}

#ifdef _WIN32
static HANDLE children[WORKERS], shared, text;
static SECURITY_ATTRIBUTES inherit = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };
static uint64_t now(void) { return GetTickCount64(); }
static void pause_poll(void) { Sleep(1); }

static HANDLE spawn(const char *exe, char *cmd, int handles) {
    STARTUPINFOA si = { sizeof(STARTUPINFOA) };
    PROCESS_INFORMATION pi;
    if (!CreateProcessA(exe, cmd, NULL, NULL, handles, 0, NULL, NULL, &si, &pi)) return NULL;
    CloseHandle(pi.hThread);
    return pi.hProcess;
}

static int map_worker(const char *path, size_t *size, Word *key) {
    HANDLE probe = spawn(path, NULL, FALSE);
    if (!probe) return 1;
    DWORD result;
    if (WaitForSingleObject(probe, 5000) != WAIT_OBJECT_0) {
        TerminateProcess(probe, 124);
        return 124;
    }
    if (!GetExitCodeProcess(probe, &result) || result > 0x7fffffff) return 1;
    CloseHandle(probe);
    *key = result;
    HANDLE f = CreateFileA(path, GENERIC_READ | GENERIC_EXECUTE, FILE_SHARE_READ,
                           NULL, OPEN_EXISTING, 0, NULL);
    LARGE_INTEGER n;
    if (f == INVALID_HANDLE_VALUE || !GetFileSizeEx(f, &n)) return 1;
    *size = (size_t)n.QuadPart;
    text = CreateFileMappingA(f, &inherit, PAGE_EXECUTE_READ, 0, 0, NULL);
    CloseHandle(f);
    shared = CreateFileMappingA(INVALID_HANDLE_VALUE, &inherit, PAGE_READWRITE, 0, sizeof *page, NULL);
    if (!shared || !text) return 1;
    entry = MapViewOfFile(text, FILE_MAP_READ, 0, 0, 0);
    page = MapViewOfFile(shared, FILE_MAP_WRITE, 0, 0, 0);
    return !entry || !page;
}

/* Raw PE has no portable relocation for a function address. In this
 * fixture the first two-argument function follows the entry jump to
 * __c_init. Match the two incoming slot stores and jump to its body,
 * confined to the entry stub; refuse changes to the calling convention. */
static size_t raw_offset(size_t size) {
    /* DOS e_lfanew, PE signature, 20-byte COFF header, optional header,
     * then the first 40-byte section record. */
    if (size < 64 || memcmp(entry, "MZ", 2)) return size;
    size_t pe = *(const DWORD *)(entry + 60);
    if (pe > size || size - pe < 264 || memcmp(entry + pe, "PE\0\0", 4) ||
        !*(const unsigned short *)(entry + pe + 6)) return size;
    unsigned machine = *(const unsigned short *)(entry + pe + 4);
    unsigned optional = *(const unsigned short *)(entry + pe + 20);
    if (optional < 240 || *(const unsigned short *)(entry + pe + 24) != 0x20b) return size;
    size_t section = pe + 24 + optional;
    if (section > size - 40 || memcmp(entry + section, ".text", 5)) return size;
    size_t text_off = *(const DWORD *)(entry + section + 20);
    if (text_off + 144 > size) return size;
    for (size_t i = text_off; i < text_off + 128; i++) {
#if defined(_M_ARM64) || defined(__aarch64__)
        if (machine != 0xaa64) return size;
        if (!(i & 3) && (entry[i + 3] & 0xfc) == 0x14 &&
            !memcmp(entry + i + 4, "\x53\x03\x00\xf9\x54\x07\x00\xf9", 8)) return i;
#else
        if (machine != 0x8664) return size;
        if (entry[i] == 0xe9 && !memcmp(entry + i + 5, "\x49\x89\x01\x49\x89\x49\x08", 7)) return i;
#endif
    }
    return size;
}

static int child_main(char **av) {
    HANDLE code = (HANDLE)(uintptr_t)strtoull(av[2], NULL, 10);
    HANDLE data = (HANDLE)(uintptr_t)strtoull(av[3], NULL, 10);
    size_t offset = (size_t)strtoull(av[4], NULL, 10);
    int id = atoi(av[5]);
    entry = MapViewOfFile(code, FILE_MAP_READ | FILE_MAP_EXECUTE, 0, 0, 0);
    page = MapViewOfFile(data, FILE_MAP_WRITE, 0, 0, 0);
    if (!entry || !page || id < 0 || id >= WORKERS) return 2;
    entry += offset;
    return participate(id);
}

static int start(const char *self, size_t offset, int id) {
    char cmd[160];
    snprintf(cmd, sizeof cmd, "host --child %llu %llu %zu %d",
             (Wide)(uintptr_t)text, (Wide)(uintptr_t)shared, offset, id);
    children[id] = spawn(self, cmd, TRUE);
    return !children[id];
}

static int collect(int id) {
    DWORD rc;
    if (WaitForSingleObject(children[id], 0) == WAIT_TIMEOUT) return -1;
    if (!GetExitCodeProcess(children[id], &rc)) return 1;
    CloseHandle(children[id]);
    children[id] = NULL;
    return rc == 0 ? 0 : 1;
}

static void stop(int id) {
    TerminateProcess(children[id], 124);
    CloseHandle(children[id]);
}
#else
static pid_t children[WORKERS];
static uint64_t now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000 + t.tv_nsec / 1000000;
}
static void pause_poll(void) { usleep(1000); }

/* Unix Tape frames read the image's stack guard from BSS. Reserve its
 * entire virtual span first, then overlay only file-backed code RX.
 * Keep the zero-fill area read-only: the worker owns no global state.
 * The freestanding Linux leaf needs no absolute data references. Its
 * preferred ELF address is already occupied by the cx-built host. */
static const unsigned char *map_text(int f, size_t *size, int tape) {
    size_t span = 0;
#ifdef __APPLE__
    struct mach_header_64 h;
    if (pread(f, &h, sizeof h, 0) != sizeof h || h.magic != MH_MAGIC_64) return MAP_FAILED;
    off_t pos = sizeof h;
    size_t text_size = 0, got_size = 0;
    uintptr_t preferred = 0;
    for (unsigned i = 0; i < h.ncmds; i++) {
        struct segment_command_64 seg;
        off_t command = pos;
        if (pread(f, &seg, sizeof seg, pos) != sizeof seg || !seg.cmdsize) return MAP_FAILED;
        pos += seg.cmdsize;
        if (seg.cmd != LC_SEGMENT_64) continue;
        if (!strcmp(seg.segname, "__TEXT")) {
            text_size = seg.filesize;
            preferred = seg.vmaddr;
            if (!tape) break;
        }
        if (!strcmp(seg.segname, "__DATA")) {
            struct section_64 got;
            if (!seg.nsects || seg.cmdsize < sizeof seg + sizeof got ||
                pread(f, &got, sizeof got, command + sizeof seg) != sizeof got ||
                strcmp(got.sectname, "__got") || got.offset != text_size ||
                got.size > seg.filesize || seg.fileoff != text_size) return MAP_FAILED;
            got_size = got.size;
            span = seg.fileoff + seg.vmsize;
            break;
        }
    }
    if (!text_size || text_size > *size) return MAP_FAILED;
    *size = text_size;
    if (!tape) return mmap(NULL, *size, PROT_READ | PROT_EXEC, MAP_PRIVATE, f, 0);
#else
    if (!tape) return mmap(NULL, *size, PROT_READ | PROT_EXEC, MAP_PRIVATE, f, 0);
    /* W^X images: an R+X load at offset 0 holding the code, then one R+W
     * load for initialized data and BSS on a later page. */
    Elf64_Ehdr h;
    Elf64_Phdr p, rw;
    if (pread(f, &h, sizeof h, 0) != sizeof h || memcmp(h.e_ident, ELFMAG, SELFMAG) || h.e_phnum != 2 ||
        pread(f, &p, sizeof p, h.e_phoff) != sizeof p || p.p_type != PT_LOAD || p.p_offset ||
        p.p_flags != (PF_R | PF_X) || p.p_filesz > *size ||
        pread(f, &rw, sizeof rw, h.e_phoff + sizeof p) != sizeof rw || rw.p_type != PT_LOAD ||
        rw.p_flags != (PF_R | PF_W) || rw.p_vaddr < p.p_vaddr + p.p_memsz ||
        rw.p_filesz > rw.p_memsz || rw.p_offset > *size || rw.p_filesz > *size - rw.p_offset) return MAP_FAILED;
    *size = p.p_filesz;
    span = rw.p_vaddr - p.p_vaddr + rw.p_memsz;
#endif
    if (span < *size) return MAP_FAILED;
    void *reserved = mmap(NULL, span, PROT_READ, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (reserved == MAP_FAILED) return MAP_FAILED;
#ifndef __APPLE__
    /* Compact ELF data may start mid-page. The reservation itself is
     * page-aligned on every host and contains no executable code yet. */
    if (rw.p_filesz) {
        char *data = (char *)reserved + (rw.p_vaddr - p.p_vaddr);
        if (mprotect(reserved, span, PROT_READ | PROT_WRITE) ||
            pread(f, data, rw.p_filesz, rw.p_offset) != (ssize_t)rw.p_filesz ||
            mprotect(reserved, span, PROT_READ)) return MAP_FAILED;
    }
#endif
#ifdef __APPLE__
    /* CX's Darwin frames look up the stack guard through __got (RIP
     * relative on x64, x28 on ARM). Rebase the local slots only. The
     * worker is freestanding; it may not call through OS import slots. */
    uintptr_t *slots = (uintptr_t *)((char *)reserved + text_size);
    if (!got_size || mprotect(slots, got_size, PROT_READ | PROT_WRITE) ||
        pread(f, slots, got_size, text_size) != (ssize_t)got_size) return MAP_FAILED;
    for (size_t i = 0; i < got_size / sizeof *slots; i++)
        if (slots[i] >= preferred && slots[i] - preferred < span)
            slots[i] = (uintptr_t)reserved + (slots[i] - preferred);
    if (mprotect(slots, got_size, PROT_READ)) return MAP_FAILED;
    darwin_got = slots;
#endif
    return mmap(reserved, *size, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_FIXED, f, 0);
}

static int map_worker(const char *path, size_t *size, Word *key, int tape) {
    int fd[2];
    if (pipe(fd)) return 1;
    pid_t probe = fork();
    if (probe < 0) return 1;
    if (!probe) {
        close(fd[0]);
        if (dup2(fd[1], STDOUT_FILENO) < 0) _exit(2);
        close(fd[1]);
        execl(path, path, (char *)NULL);
        _exit(2);
    }
    close(fd[1]);
    uint64_t deadline = now() + 5000;
    int status;
    pid_t done;
    while ((done = waitpid(probe, &status, WNOHANG)) == 0) {
        if (now() >= deadline) {
            kill(probe, SIGKILL);
            waitpid(probe, NULL, 0);
            return 124;
        }
        pause_poll();
    }
    char buf[32] = {0}, tail;
    if (done != probe || !WIFEXITED(status) || WEXITSTATUS(status) ||
        read(fd[0], buf, sizeof buf - 1) < 2 || sscanf(buf, "%u %c", key, &tail) != 1) return 1;
    close(fd[0]);
    int f = open(path, O_RDONLY);
    struct stat st;
    if (f < 0 || fstat(f, &st)) return 1;
    *size = (size_t)st.st_size;
    entry = map_text(f, size, tape);
    close(f);
    page = mmap(NULL, sizeof *page, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    return entry == MAP_FAILED || page == MAP_FAILED;
}

static int start(const char *self, size_t offset, int id) {
    (void)self;
    pid_t pid = fork();
    if (pid < 0) return 1;
    if (!pid) {
        entry += offset;
        _exit(participate(id));
    }
    children[id] = pid;
    return 0;
}

static int collect(int id) {
    int status;
    pid_t done = waitpid(children[id], &status, WNOHANG);
    if (!done) return -1;
    children[id] = 0;
    if (done < 0 || !WIFEXITED(status)) return 1;
    return WEXITSTATUS(status);
}

static void stop(int id) {
    kill(children[id], SIGKILL);
    waitpid(children[id], NULL, 0);
}
#endif

static int race(const char *self, size_t offset, uint64_t deadline) {
    int rc = 0, active = WORKERS;
#ifndef _WIN32
    Word sent = 0;
#endif
    for (int i = 0; i < WORKERS; i++) if (start(self, offset, i)) { rc = 2; break; }
    while (active && !rc) {
        if (now() >= deadline) { rc = 124; break; }
#ifndef _WIN32
        /* At most one outstanding USR1: coalescing is not a lost update.
         * The host only observes readiness and acknowledgements. */
        if (sent < SIGNALS && children[0] && __atomic_load_n(&page->ready, __ATOMIC_ACQUIRE) &&
            __atomic_load_n(&page->hits, __ATOMIC_ACQUIRE) == sent) {
            if (kill(children[0], SIGUSR1)) { rc = 3; break; }
            sent++;
        }
#endif
        for (int i = 0; i < WORKERS; i++) if (children[i]) {
            int result = collect(i);
            if (result < 0) continue;
            if (result) { fprintf(stderr, "worker %d rc=%d\n", i, result); rc = 4; break; }
            active--;
        }
        if (active) pause_poll();
    }
    for (int i = 0; i < WORKERS; i++) if (children[i]) stop(i);
#ifndef _WIN32
    if (!rc && sent != SIGNALS) return 5;
#endif
    return rc;
}

static int permutation(const Word *tickets, Word count) {
    static unsigned char seen[TOTAL];
    memset(seen, 0, count);
    for (Word i = 0; i < count; i++) {
        Word t = tickets[i];
        if (t >= count || seen[t]) return 0;
        seen[t] = 1;
    }
    return 1;
}

static int writeback(const Word *expected) {
    for (int i = 0; i < WORKERS; i++) if (expected[i] != 0) return 0;
    return 1;
}

static int verify(void) {
    if (page->fetch != TOTAL || page->cas != TOTAL) return 10;
    if (!permutation(page->fetch_ticket, TOTAL) || !permutation(page->cas_ticket, TOTAL)) return 11;
    if (page->byte != (unsigned char)TOTAL || page->half != (unsigned short)TOTAL ||
        page->left != GUARD || page->right != GUARD) return 12;
    if (!page->turns || page->hits != SIGNALS || page->sum != page->turns + SIGNALS) return 13;
    if (!writeback(page->good) || writeback(page->broken)) return 14;
    if (page->plain != 1 || page->split != 1 || permutation(page->stale, WORKERS) ||
        permutation(page->unlocked, WORKERS)) return 15;
    if (page->issued != TOTAL || page->remaining != 0) return 18;
    if (!permutation(page->up_ticket, TOTAL) || !permutation(page->down_ticket, TOTAL)) return 19;
    Word mask = (1u << WORKERS) - 1;
    for (Word i = 0; i < LITMUS; i++) {
        if (page->x[i] != 1 || page->y[i] != 1 || page->rx[i] > 1 || page->ry[i] > 1 ||
            !(page->rx[i] | page->ry[i])) return 16;
        if (page->published[i] != 1 || page->received[i] != i + 1) return 17;
        if (page->set[i] != mask || page->toggle[i] != (5 ^ mask) || page->clear[i] != (255 & ~mask)) return 20;
        if (page->sx[i] != 1 || page->sy[i] != 1 || page->srx[i] > 1 || page->sry[i] > 1 ||
            !(page->srx[i] | page->sry[i])) return 21;
    }
    return 0;
}

int main(int argc, char **argv) {
#ifdef _WIN32
    if (load_kernel()) return 2;
    if (argc == 6 && !strcmp(argv[1], "--child")) return child_main(argv);
#endif
    if (argc != 4 || strcmp(argv[2], NATIVE) || (strcmp(argv[3], "default") && strcmp(argv[3], "tape"))) return 2;
    uint64_t begin = now();
    Word key;
    size_t size;
#ifdef _WIN32
    int rc = map_worker(argv[1], &size, &key);
#else
    int rc = map_worker(argv[1], &size, &key, !strcmp(argv[3], "tape"));
#endif
    if (rc) { fprintf(stderr, "worker map/probe rc=%d\n", rc); return rc; }
    size_t offset = size;
#ifdef _WIN32
    if (!strcmp(argv[3], "tape")) {
        if (key) return 2;
        offset = raw_offset(size);
    } else
#endif
    for (size_t i = 0; i + PREFIX <= size; i++) if (fingerprint(entry + i) == key) {
        if (offset != size) { fputs("ambiguous worker entry\n", stderr); return 2; }
        offset = i;
    }
    if (offset == size) { fputs("missing worker entry\n", stderr); return 2; }
    page->left = page->right = GUARD;
    memset(page->good, 0xff, sizeof page->good);
    memset(page->fetch_ticket, 0xff, sizeof page->fetch_ticket);
    memset(page->cas_ticket, 0xff, sizeof page->cas_ticket);
    memset(page->up_ticket, 0xff, sizeof page->up_ticket);
    memset(page->down_ticket, 0xff, sizeof page->down_ticket);
    uint64_t start_ms = now();
    rc = race(argv[0], offset, begin + 30000);
    uint64_t ms = now() - start_ms;
    if (!rc) rc = verify();
    if (rc) {
        fprintf(stderr, "ATOMIC_STRESS %s %s %s rc=%d fetch=%llu cas=%u hits=%u\n",
                NATIVE, argv[3], rc == 124 ? "timeout" : "FAIL", rc, page->fetch, page->cas, page->hits);
        return rc;
    }
    Wide retries = 0;
    for (int i = 0; i < WORKERS; i++) retries += page->failures[i];
    const char *commit = getenv("ATOMIC_COMMIT");
    printf("ATOMIC_HOST commit=%s native=%s cc=cx\n", commit ? commit : "local", NATIVE);
    printf("ATOMIC_STRESS target=%s backend=%s isa=%s workers=%d rounds=%d fetch=%llu cas=%u retries=%llu "
           "tickets=%d/%d negative=3/3 signal=%s:%u/%d message=%d sb=%d ms=%llu pairs_per_s=%llu PASS\n",
           NATIVE, argv[3], STRESS_ISA, WORKERS, ROUNDS, page->fetch, page->cas, retries,
           2 * TOTAL, 2 * TOTAL, DELIVERY, page->hits, SIGNALS, LITMUS, LITMUS,
           (Wide)ms, (Wide)TOTAL * 1000 / (ms ? ms : 1));
    printf("C11_ATOMIC_STRESS target=%s backend=%s implicit_tickets=%d/%d implicit_bits=%d implicit_sb=%d PASS\n",
           NATIVE, argv[3], 2 * TOTAL, 2 * TOTAL, LITMUS, LITMUS);
    return 0;
}
