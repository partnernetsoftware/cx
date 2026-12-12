#include <dirent.h>
#include <errno.h>

int main(void) {
    errno = 0;
    DIR *d = opendir("cx-oracle-missing-53bc8e74/child");
    if (d) { closedir(d); return 1; }
    return errno == ENOENT ? 0 : 2;
}
