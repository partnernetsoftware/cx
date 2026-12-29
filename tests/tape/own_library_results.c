/* A program that declares library functions itself, some with another integer result than the library's: the value is
 * the library's in the type the program wrote.  Run by tools/check-darwin-run.cx. */
int printf(const char *, ...);
int open(const char *, int, ...);
int lseek(int, long, int);
int read(int, void *, unsigned long);
unsigned close(int);

int main(int argc, char **argv) {
    char c[4];
    int fd = open(argv[0], 0);
    if (fd < 0) return 1;
    long far = lseek(fd, 0x180000001, 0), small = lseek(fd, 7, 0);
    printf("lseek %ld %ld %d\n", far, small, (int)sizeof lseek(fd, 7, 0));
    int (*seek)(int, long, int) = lseek;
    far = seek(fd, 0x180000001, 0), small = seek(fd, 0, 0);
    printf("pointer %ld %ld\n", far, small);
    printf("read %d\n", read(fd, c, 4));
    long bad = read(-1, c, 1);
    printf("read %ld %d\n", bad, bad < 0);
    unsigned long done = close(fd), twice = close(fd);
    printf("close %lu %lu\n", done, twice);
    return 0;
}
