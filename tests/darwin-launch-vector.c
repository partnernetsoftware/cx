#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv, char **envp, char **apple) {
    if (argc != 3 || __argc() != argc || __argv(-1) || __argv(argc)) return 1;
    if (strcmp(__argv(1), "one")) return 2;
    int empty = !strcmp(__argv(2), "empty");
    if (!empty && strcmp(__argv(2), "two")) return 2;
    const char *value = getenv("CX_DARWIN_STARTUP_PROBE");
    if (empty ? (value || *envp) : (!value || strcmp(value, "from-launch"))) return 3;

    int slot = argc + 1;
    while (*envp) {
        if (__argv(slot++) != *envp++) return 4;
    }
    if (__argv(slot++)) return 5;

    const char *self = 0;
    while (*apple) {
        const char *entry = *apple++;
        if (__argv(slot++) != entry) return 6;
        if (!strncmp(entry, "executable_path=", 16)) self = entry + 16;
    }
    if (__argv(slot) || __argv(slot + 1) || __argv(0x7fffffff)) return 7;
    if (!self || self[0] != '/' || argv[0][0] != '/' ||
        strcmp(strrchr(self, '/'), strrchr(argv[0], '/'))) return 8;
    return 0;
}
