/* The two process functions of the runtime, called by name and without a declaration, as tools/spec-native-collect.cx
 * does, then by cx_runv_timeout in one program with them.  This program starts itself: the child writes one line to
 * standard output and one to standard error and exits with 23.  Built with --cx-internal; run by tools/check-win-host-calls.cx. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

static int started(const char *self, const char *out, const char *err) {
    char cmd[1200];
    unsigned char sa[24] = {0}, si[104] = {0}, pi[24] = {0};
    long process, thread;
    unsigned int code = 0;
    sa[0] = 24;
    sa[16] = 1; /* the child inherits the handles */
    long to = (long)__cx_win_create_out(out, sa), errors = (long)__cx_win_create_out(err, sa);
    if (to == -1 || errors == -1) return -1;
    si[0] = 104;
    si[61] = 1; /* STARTF_USESTDHANDLES */
    memcpy(si + 88, &to, 8);
    memcpy(si + 96, &errors, 8);
    snprintf(cmd, sizeof cmd, "\"%s\" child", self);
    int ok = __cx_win_spawn(cmd, si, pi);
    CloseHandle((void *)to);
    CloseHandle((void *)errors);
    if (!ok) return -2;
    memcpy(&process, pi, 8);
    memcpy(&thread, pi + 8, 8);
    if (WaitForSingleObject((void *)process, 10000)) return -3;
    if (!GetExitCodeProcess((void *)process, &code)) return -4;
    CloseHandle((void *)thread);
    CloseHandle((void *)process);
    return (int)code;
}

static int holds(const char *path, const char *want) {
    char text[64] = {0};
    FILE *f = fopen(path, "r");
    if (!f) return 0;
    size_t n = fread(text, 1, sizeof text - 1, f);
    fclose(f);
    remove(path);
    return n && !strcmp(text, want);
}

int main(int argc, char **argv) {
    static const char out[] = "win_process_parts.out", err[] = "win_process_parts.err";
    if (argc == 2) {
        puts("to the output");
        fputs("to the errors\n", stderr);
        return 23;
    }
    int rc = started(argv[0], out, err), fail = rc != 23;
    if (fail) printf("exit code %d\n", rc);
    if (!holds(out, "to the output\n")) { fail++; puts("standard output"); }
    if (!holds(err, "to the errors\n")) { fail++; puts("standard error"); }
    if (__cx_win_create_out("no-such-directory/file", 0) != -1) { fail++; puts("a file that cannot be made"); }
    char *av[] = {argv[0], "child", 0}, *text = 0;
    size_t n = 0;
    rc = cx_runv_timeout(av, 10, &text, &n);
    if (rc != 23 || !text || !strstr(text, "to the output") || !strstr(text, "to the errors")) { fail++; printf("cx_runv_timeout %d\n", rc); }
    free(text);
    if (!fail) puts("WIN_PROCESS_PARTS PASS");
    return fail != 0;
}
