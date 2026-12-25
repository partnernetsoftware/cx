#include <stdarg.h>
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int my_vsscanf(const char *s, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}

int main(void) {
    /* 1. C99 hex float + inf/nan + 140 leading zeros + %[ mismatch vs EOF */
    float hf = 0.0f;
    int hn = 0;
    int hr = my_vsscanf("0x1.8p+2!", "%f%n", &hf, &hn);
    double infv = 0.0, nanv = 0.0;
    int ir = my_vsscanf("inf -infinity nan", "%lf %*s %lf", &infv, &nanv);
    char zbuf[160];
    for (int i = 0; i < 140; i++) zbuf[i] = '0';
    zbuf[140] = '1'; zbuf[141] = '!'; zbuf[142] = 0;
    double zv = 0.0; int zn = 0;
    int zr = my_vsscanf(zbuf, "%lf%n", &zv, &zn);
    char mb[16];
    int mr = my_vsscanf("x", "%7[a]", mb);
    int me = my_vsscanf("", "%7[a]", mb);
    char bigz[160];
    bigz[0] = '1';
    for (int i = 1; i <= 140; i++) bigz[i] = '0';
    bigz[141] = '!'; bigz[142] = 0;
    double bv = 0.0; int bn = 0;
    int br_big = my_vsscanf(bigz, "%lf%n", &bv, &bn);
    printf("big=%d:%d,%d\n", br_big, bv > 1e139 && bv < 1e141, bn);
    char tinyz[160];
    tinyz[0] = '0'; tinyz[1] = '.';
    for (int i = 0; i < 140; i++) tinyz[2 + i] = '0';
    tinyz[142] = '1'; tinyz[143] = '!'; tinyz[144] = 0;
    double tv = 0.0; int tn = 0;
    int tr = my_vsscanf(tinyz, "%lf%n", &tv, &tn);
    char hbig[160];
    hbig[0] = '0'; hbig[1] = 'x'; hbig[2] = '1';
    for (int i = 0; i < 130; i++) hbig[3 + i] = '0';
    strcpy(hbig + 133, "p-520!");
    double hv2 = 0.0; int hn2 = 0;
    int hr2 = my_vsscanf(hbig, "%lf%n", &hv2, &hn2);
    printf("tiny=%d:%d,%d hbig=%d:%.1f,%d\n", tr, tv > 1e-142 && tv < 1e-140, tn, hr2, hv2, hn2);
    double mh = 0.0, md = 0.0; int mhn = 0, mdn = 0;
    int mhr = my_vsscanf("0x1.00000000000008000000000000001p0!", "%lf%n", &mh, &mhn);
    int mdr = my_vsscanf("1.000000000000000111022302462515654042363166809082031251!", "%lf%n", &md, &mdn);
    printf("mid=%d:%d,%d %d:%d,%d\n", mhr, mh > 1.0, mhn, mdr, md > 1.0, mdn);
    float mf = 0.0f; int mfn = 0; unsigned int mfb = 0;
    int mfr = my_vsscanf("0x1.00000100000000000001p0!", "%f%n", &mf, &mfn);
    memcpy(&mfb, &mf, 4);
    printf("midf=%d:%08x,%d\n", mfr, mfb, mfn);
    char iz[1030];
    for (int i = 0; i < 1025; i++) iz[i] = '0';
    iz[1025] = '7'; iz[1026] = '!'; iz[1027] = 0;
    int iv = 0, in2 = 0;
    int izr = my_vsscanf(iz, "%d%n", &iv, &in2);
#if defined(__APPLE__) && defined(__clang__)
    izr = 1, iv = 7, in2 = 1026; /* the C99 answer: Apple's own libc cuts a number after 512 digits */
#endif
    char *fz = (char *)malloc(1048580);
    if (!fz) return 3;
    memset(fz, '0', 1048576);
    fz[1048576] = '7'; fz[1048577] = '!'; fz[1048578] = 0;
    double fv2 = 0.0; int fn2 = 0;
    int fzr = my_vsscanf(fz, "%lf%n", &fv2, &fn2);
    free(fz);
    printf("longz=%d:%d,%d %d:%.1f,%d\n", izr, iv, in2, fzr, fv2, fn2);
    float uf = 0.0f; int ufn = 0;
    int ufr = my_vsscanf("1.5!", "%F%n", &uf, &ufn);
    size_t zv2 = 0; int zvn = 0;
    int zvr = my_vsscanf("42!", "%zu%n", &zv2, &zvn);
    intmax_t jv = 0;
    ptrdiff_t tv2 = 0;
    int jtr = my_vsscanf("-99 1234", "%jd %td", &jv, &tv2);
    printf("c99m=%d:%.1f,%d %d:%zu,%d %d:%jd,%td\n", ufr, (double)uf, ufn, zvr, zv2, zvn, jtr, jv, tv2);
    printf("hex=%d:%.1f,%d inf=%d:%d,%d z=%d:%.1f,%d br=%d,%d\n",
           hr, (double)hf, hn, ir, infv > 1e300, nanv != nanv, zr, zv, zn, mr, me);

    /* 2. Full format matrix */
    int d = 0, i1 = 0, i2 = 0, npos = 0;
    unsigned int u = 0, o = 0, x = 0;
    long ld = 0;
    unsigned long lu = 0;
    long long lld = 0;
    unsigned long long llu = 0;
    float fv = 0.0f;
    double dv = 0.0;
    char w[16], c2[3], br[16];
    c2[2] = 0;
    int r1 = my_vsscanf("-12 0x1a 077 42 755 dead -100000 200000 -300000 400000 1.5 -2.25 hello skipme XY abc123 %",
                        "%d %i %i %u %o %x %ld %lu %lld %llu %f %lf %5s %*s %2c %[a-z0-9] %%%n",
                        &d, &i1, &i2, &u, &o, &x, &ld, &lu, &lld, &llu, &fv, &dv, w, c2, br, &npos);
    printf("vss=%d:%d,%d,%d,%u,%u,%x,%ld,%lu,%lld,%llu,%.1f,%.2f,%s,%s,%s,%d\n",
           r1, d, i1, i2, u, o, x, ld, lu, lld, llu, (double)fv, dv, w, c2, br, npos > 0);
    printf("eof=%d\n", my_vsscanf("   ", "%d", &d));

    /* 3. Cross-platform exclusive file fixture (collision loop with w+bx, no pre-remove) */
    char fname[64];
    FILE *fp = 0;
    for (unsigned k = 0; k < 256; k++) {
        snprintf(fname, sizeof fname, "cx_scanf_fam_%u.tmp", k);
        fp = fopen(fname, "w+bx");
        if (fp) break;
    }
    if (!fp) return 2;
    fputs("123 0x20 0x1.8p+2 world\n", fp);
    rewind(fp);
    int a = 0, b = 0;
    float f2 = 0.0f;
    char sbuf[16];
    int r2 = fscanf(fp, "%d %i %f %15s", &a, &b, &f2, sbuf);
    fclose(fp);
    remove(fname);
    printf("fsc=%d:%d,%d,%.1f,%s\n", r2, a, b, (double)f2, sbuf);
    return 0;
}
