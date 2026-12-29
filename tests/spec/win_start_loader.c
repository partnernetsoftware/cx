/* Usage: win_start_loader PROGRAM.exe [no-module|no-symbol|init-fails|no-list|init-fails-late]
 * tools/check-main-envp.cx runs the start and main of a Windows program with this on Linux.  It is no Windows: the image is
 * mapped at its base, and its imports are a few functions of this file, which know the arguments "one" and "two words" and
 * an environment of two variables; every other import returns 0.  The second argument makes one step of the start fail.
 * The exit status is that of the program; 99 is an error of the loader. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

enum { IMAGE_MAX = 1 << 23 };

static char *start_list[] = {"PATH=nowhere", "CX_ENVP_START=from launch", 0};
static char *arguments[] = {"program", "one", "two words", 0}, **argument_list = arguments;
static char **list;
static int argument_count = 3;
static const char *fault = "";

static int initialize(void) {
    if (!strcmp(fault, "init-fails")) return -1;
    if (strcmp(fault, "no-list")) list = start_list;
    return strcmp(fault, "init-fails-late") ? 0 : -1;
}
static char ***list_place(void) { return &list; }
static int *count_place(void) { return &argument_count; }
static char ***argument_place(void) { return &argument_list; }
static void leave(int status) { _exit(status); }
static int terminate(void *process, unsigned status) { _exit(process == (void *)-1 ? (int)status : 99); return 0; }
static long zero(void) { return 0; }
static void *load(const char *name) { return !strcmp(fault, "no-module") && strstr(name, "-crt-environment-") ? 0 : (void *)name; }

/* A function of this file for a caller of Windows: on x86_64 the first two arguments come in rcx and rdx. */
static void *entry(void *fn) {
#ifdef __x86_64__
    static unsigned char *page, *end;
    static const unsigned char head[] = {0x57, 0x56, 0x48, 0x89, 0xcf, 0x48, 0x89, 0xd6, 0x48, 0x83, 0xec, 8, 0x48, 0xb8},
                               tail[] = {0xff, 0xd0, 0x48, 0x83, 0xc4, 8, 0x5e, 0x5f, 0xc3};
    /* push rdi, rsi; mov rdi, rcx; mov rsi, rdx; sub rsp, 8; mov rax, FN; call rax; add rsp, 8; pop rsi, rdi; ret */
    if (!page) end = page = mmap(0, 65536, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (page == MAP_FAILED || end + 32 > page + 65536) _exit(99);
    unsigned char *at = end;
    memcpy(at, head, 14);
    memcpy(at + 14, &fn, 8);
    memcpy(at + 22, tail, 9);
    end += 32;
    return at;
#else
    return fn;
#endif
}

static void *find(const char *name) {
    if (!strcmp(name, "_initialize_narrow_environment")) return entry((void *)initialize);
    if (!strcmp(name, "__p__environ")) return entry((void *)list_place);
    if (!strcmp(name, "__p___argc")) return entry((void *)count_place);
    if (!strcmp(name, "__p___argv")) return entry((void *)argument_place);
    if (!strcmp(name, "exit") || !strcmp(name, "_exit") || !strcmp(name, "ExitProcess")) return entry((void *)leave);
    if (!strcmp(name, "TerminateProcess")) return entry((void *)terminate);
    if (!strcmp(name, "LoadLibraryA")) return entry((void *)load);
    return 0;
}
static void *symbol(void *module, const char *name) {
    (void)module;
    return !strcmp(fault, "no-symbol") && !strcmp(name, "__p__environ") ? 0 : find(name);
}

static unsigned word(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }

int main(int argc, char **argv) {
    static unsigned char file[IMAGE_MAX];
    FILE *f = argc > 1 ? fopen(argv[1], "rb") : 0;
    size_t n = f ? fread(file, 1, sizeof file, f) : 0;
    if (argc > 2) fault = argv[2];
    if (n < 1024 || n == sizeof file) return 99;
    unsigned char *pe = file + word(file + 60), *optional = pe + 24;
    unsigned size = word(optional + 56);
    void *base = (void *)(word(optional + 24) | (unsigned long long)word(optional + 28) << 32);
    unsigned char *image = mmap(base, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (image != base) return 99;
    unsigned char *section = optional + (pe[20] | pe[21] << 8);
    for (int i = 0; i < pe[6]; i++, section += 40) memcpy(image + word(section + 12), file + word(section + 20), word(section + 16));
    for (unsigned char *dll = image + word(optional + 120); word(dll + 12); dll += 20)
        for (void **slot = (void **)(image + word(dll + 16)); *slot; slot++) {
            const char *name = (char *)image + (size_t)*slot + 2;
            void *fn = !strcmp(name, "GetProcAddress") ? entry((void *)symbol) : find(name);
            *slot = fn ? fn : entry((void *)zero);
        }
    if (mprotect(image, size, PROT_READ | PROT_WRITE | PROT_EXEC)) return 99;
    ((void (*)(void))(image + word(optional + 16)))();
    return 99;
}
