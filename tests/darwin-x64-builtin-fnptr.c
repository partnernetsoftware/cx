/* Permanent diff-oracle test for stdio builtin function pointers:
 * - 3 fprintf signatures x 4 pointer sources (local, param, struct field, array element)
 * - fixed-arity stdio builtins from fe_builtin_address (getc, fgetc, strlen)
 * Compared byte-for-byte against host cc/clang on default and --via-tape. */
#include <stdio.h>
#include <string.h>

typedef int (*fp_fn)(FILE *, const char *, ...);
typedef int (*getc_fn)(FILE *);
typedef size_t (*strlen_fn)(const char *);

struct BuiltinOps {
    fp_fn fp;
    getc_fn gc;
    getc_fn fgc;
    strlen_fn sl;
};

static int call_param(fp_fn f, int tag) {
    int n1 = f(stdout, "S1:%d:%d:%.2f\n", tag, 42, 3.25);
    int n2 = f(stdout, "S2:%d:%d:%d:%d:%d:%.2f:%s\n", tag, 1, 2, 3, 4, 2.5, "idx6");
    int n3 = f(stdout, "S3:%d:%d:%d:%d:%d:%d:%.2f:%.2f:%.2f:%s\n", tag, 1, 2, 3, 4, 5, 1.5, 2.5, 3.5, "tail");
    return n1 + n2 + n3;
}

static int (*g_fp)(FILE *, const char *, ...) = &fprintf;
static int (*g_gc)(FILE *) = &getc;
static int (*g_fgc)(FILE *) = &fgetc;

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    fp_fn loc = g_fp;
    struct BuiltinOps ops;
    ops.fp = g_fp;
    ops.gc = g_gc;
    ops.fgc = g_fgc;
    ops.sl = strlen;
    fp_fn arr[2];
    arr[0] = g_fp;
    arr[1] = g_fp;

    /* 1. Local pointer */
    int t1 = loc(stdout, "S1:1:%d:%.2f\n", 42, 3.25);
    t1 += loc(stdout, "S2:1:%d:%d:%d:%d:%.2f:%s\n", 1, 2, 3, 4, 2.5, "idx6");
    t1 += loc(stdout, "S3:1:%d:%d:%d:%d:%d:%.2f:%.2f:%.2f:%s\n", 1, 2, 3, 4, 5, 1.5, 2.5, 3.5, "tail");
    /* 2. Function parameter */
    int t2 = call_param(g_fp, 2);
    /* 3. Struct field */
    int t3 = ops.fp(stdout, "S1:3:%d:%.2f\n", 42, 3.25);
    t3 += ops.fp(stdout, "S2:3:%d:%d:%d:%d:%.2f:%s\n", 1, 2, 3, 4, 2.5, "idx6");
    t3 += ops.fp(stdout, "S3:3:%d:%d:%d:%d:%d:%.2f:%.2f:%.2f:%s\n", 1, 2, 3, 4, 5, 1.5, 2.5, 3.5, "tail");
    /* 4. Array element */
    int t4 = arr[1](stdout, "S1:4:%d:%.2f\n", 42, 3.25);
    t4 += arr[1](stdout, "S2:4:%d:%d:%d:%d:%.2f:%s\n", 1, 2, 3, 4, 2.5, "idx6");
    t4 += arr[1](stdout, "S3:4:%d:%d:%d:%d:%d:%.2f:%.2f:%.2f:%s\n", 1, 2, 3, 4, 5, 1.5, 2.5, 3.5, "tail");

    /* Fixed-arity stdio builtins: strlen, getc, fgetc */
    size_t sl1 = ops.sl("hello");
    size_t sl2 = ops.sl("");
    const char *fname = argv[1];
    FILE *wf = fopen(fname, "wb");
    if (!wf) return 2;
    fputs("AB", wf);
    fclose(wf);
    FILE *rf = fopen(fname, "rb");
    if (!rf) { remove(fname); return 3; }
    int c1 = ops.gc(rf);
    int c2 = ops.fgc(rf);
    int c3 = ops.gc(rf);
    fclose(rf);
    remove(fname);

    printf("SUM=%d,%d,%d,%d SL=%lu,%lu GC=%d,%d,%d\n",
           t1, t2, t3, t4, (unsigned long)sl1, (unsigned long)sl2, c1, c2, c3 == EOF ? -1 : c3);
    return 0;
}
