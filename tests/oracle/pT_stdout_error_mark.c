/* oracle: puts and putchar that the system refuses set the error indicator of stdout.  The exit status counts the
 * calls that left it clear, as standard output is closed. */
#include <stdio.h>
#include <unistd.h>

static int clear(void) {
    fflush(stdout);
    int n = !ferror(stdout);
    clearerr(stdout);
    return n;
}

int main(void) {
    int n = !clear();
    puts("open");
    putchar('o');
    putchar('\n');
    n += !clear();
    close(1);
    n += (puts("text"), clear());
    n += (putchar('t'), clear());
    return n;
}
