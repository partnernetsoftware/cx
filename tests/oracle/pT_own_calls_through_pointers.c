/* Functions of the program with names of system calls, by name and through a pointer. */
int printf(const char *, ...);
static int write(int a, const char *b, int c) { return a * 100 + b[0] * 10 + c; }
static int read(int a, int b, int c, int d, int e) { return a + b * 10 + c * 100 + d * 1000 + e * 10000; }
static double lseek(double a, int b, double c) { return a + b * 10 + c * 100; }
static int (*kept)(int, const char *, int) = write;
int main(void) {
    int (*w)(int, const char *, int) = write;
    int (*r)(int, int, int, int, int) = read;
    double (*s)(double, int, double) = lseek;
    printf("%d %d %d %d\n", write(3, "A", 7), w(3, "A", 7), kept(3, "A", 7), w == write && w == kept);
    printf("%d %d\n", read(1, 2, 3, 4, 5), r(1, 2, 3, 4, 5));
    printf("%.1f %.1f\n", lseek(1.5, 2, 3.0), s(1.5, 2, 3.0));
    return 0;
}
