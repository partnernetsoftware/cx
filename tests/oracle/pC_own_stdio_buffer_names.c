/* A program with functions of its own named setvbuf, setbuf and freopen, next to streams of the library, calls its own. */
#include <stdio.h>

static int set;
int setvbuf(FILE *stream, char *buffer, int mode, size_t size) { return stream && !buffer ? mode * 10 + (int)size : -1; }
void setbuf(FILE *stream, char *buffer) { set = stream && buffer ? 5 : 6; }
FILE *freopen(const char *path, const char *mode, FILE *stream) { return path[0] == mode[0] ? stream : (FILE *)0; }

int main(void) {
    char buffer[8];
    setbuf(stdout, buffer);
    fputs("streams\n", stdout);
    printf("%d %d %d %d %d\n", setvbuf(stderr, 0, 4, 2), set, freopen("r", "r", stdout) == stdout, freopen("a", "w", stdout) == 0, ferror(stdout) != 0);
    return fflush(stdout) != 0;
}
