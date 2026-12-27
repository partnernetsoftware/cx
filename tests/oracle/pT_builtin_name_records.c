// covers: C99-6.7.7
// covers: C99-6.2.3
int printf(const char *, ...);
struct tm { char x; double d; };
typedef struct { char c[3]; } FILE;
typedef struct { char c[3]; } DIR;
typedef struct { char c[3]; } size_t;

int main(void) {
    typedef char int32_t;
    typedef char pid_t;
    struct tm t = {'a', 2.5};
    printf("%d %d %d %d %d %d %g\n", (int)sizeof(FILE), (int)sizeof(DIR), (int)sizeof(size_t),
           (int)sizeof(int32_t), (int)sizeof(pid_t), (int)sizeof t, t.d);
    return 0;
}
