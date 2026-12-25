// covers: C11-6.5.1.1
// FILE and DIR are ordinary names in a program that does not include their headers.
int printf(const char *, ...);
typedef int FILE;
typedef struct { int x; double y; } DIR;

static int read_file(FILE *p) { return *p; }
static double read_dir(DIR *p) { return p->x + p->y; }

int main(void) {
    int (*file)(int *) = read_file;
    double (*dir)(DIR *) = read_dir;
    FILE number = 7;
    DIR both = {3, 4.5};
    printf("%d %d\n", _Generic(file, int (*)(FILE *): 1, default: 0), _Generic(read_file, int (*)(int *): 1, default: 0));
    printf("%d %d\n", _Generic(dir, double (*)(DIR *): 1, default: 0), _Generic(read_dir, double (*)(void *): 1, default: 0));
    printf("%d %g %d %d\n", file(&number), dir(&both), (int)sizeof(FILE), (int)sizeof(DIR));
    return 0;
}
