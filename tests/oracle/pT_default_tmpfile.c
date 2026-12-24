#include <stdio.h>
#include <string.h>

int main(void) {
    FILE *f = tmpfile();
    if (!f) { printf("open_fail\n"); return 1; }
    const char *msg = "hello tmpfile 12345";
    size_t n = strlen(msg);
    if (fwrite(msg, 1, n, f) != n) { fclose(f); printf("write_fail\n"); return 1; }
    rewind(f);
    char buf[64];
    memset(buf, 0, sizeof buf);
    size_t r = fread(buf, 1, n, f);
    fclose(f);
    printf("ok %zu %s\n", r, buf);
    return r == n && strcmp(buf, msg) == 0 ? 0 : 1;
}
