/* Preprocessed text names its place in lines like # 300 "bar.c" 1 3 4. */
int printf(const char *, ...);

# 300 "bar.c"
int a = __LINE__; const char *file_a = __FILE__;
# 10 "inner.h" 1
int b = __LINE__; const char *file_b = __FILE__;
# 7 "deeper.h" 1 3 4
int c = __LINE__; const char *file_c = __FILE__;
# 12 "inner.h" 2
int d = __LINE__; const char *file_d = __FILE__;
# 302 "bar.c" 2
int e = __LINE__; const char *file_e = __FILE__;
#if __LINE__ != 303
#error line
#endif
#define PLACE 77
# /* c */ 40
int f = __LINE__; const char *file_f = __FILE__;
#   50 "a \"b\".c" 3
int g = __LINE__; const char *file_g = __FILE__;
#line PLACE "last.c"
int h = __LINE__; const char *file_h = __FILE__;
# 0 "zero.c"
int i = __LINE__;

int main(void) {
    printf("%d %s %d %s %d %s\n", a, file_a, b, file_b, c, file_c);
    printf("%d %s %d %s %d %s\n", d, file_d, e, file_e, f, file_f);
    printf("%d %s %d %s %d %d\n", g, file_g, h, file_h, i, __LINE__);
    return 0;
}
