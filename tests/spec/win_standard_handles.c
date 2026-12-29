/* What a child process of a Windows program gets for descriptors 0, 1 and 2 after dup2, and how the program ends.
 *   out FILE, err FILE: descriptor 1 or 2 is FILE, then the command interpreter writes "child" to it;
 *   in FILE: descriptor 0 is FILE, and the command looks for "typed" in what it reads: exit 0 when it is there;
 *   abort: the program ends at once, without a message box that waits. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "abort")) abort();
    if (argc != 3) return 90;
    int in = !strcmp(argv[1], "in"), err = !strcmp(argv[1], "err");
    int fd = open(argv[2], in ? O_RDONLY : O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd < 3) return 91;
    if (dup2(fd, in ? 0 : err ? 2 : 1) < 0) return 92;
    if (close(fd)) return 93;
    return system(in ? "findstr typed >NUL" : err ? "echo child 1>&2" : "echo child");
}
