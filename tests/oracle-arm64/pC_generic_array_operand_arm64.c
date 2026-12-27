/* The operand of _Generic decays: an array selects the pointer to its element. The qualifiers behind the pointer count,
 * those of the value itself do not. */
#include <stdio.h>

struct rec { int n[5]; const short k[4]; signed char s[3]; const char *text; char *const fixed; const int limit; };

int gi[5];
const int gk[4] = {1};
short rows[2][3];
const char names[2][4] = {"abc", "de"};
signed char gs[6];
unsigned char gu[6];
unsigned long long gq[2];
const char *texts[3];
int *ptrs[3];
const int *reader = gk;
const signed char *small = gs;
double real[2];
struct rec recs[2];
struct rec *rec;
const struct rec *seen;
const int constant = 3;

#define INT(e) _Generic((e), int: 1, int *: 2, const int *: 3, int **: 4, int (*)[5]: 5, const int **: 6, default: 0)
#define SHORT(e) _Generic((e), short: 1, short *: 2, const short *: 3, short (*)[3]: 4, default: 0)
#define CHAR(e) _Generic((e), char: 1, char *: 2, const char *: 3, const char **: 4, const char (*)[4]: 5, \
    signed char: 6, signed char *: 7, const signed char *: 8, unsigned char: 9, unsigned char *: 10, default: 0)

static int parameters(int a[5], const int b[4], short r[2][3], const signed char *s) {
    return INT(a) * 1000 + INT(b) * 100 + SHORT(r) * 10 + CHAR(s);
}

int main(void) {
    int li[5] = {0};
    const short lk[2] = {1, 2};
    static signed char ls[3];
    rec = recs;
    seen = recs;
    printf("%d %d %d %d %d\n", INT(gi), INT((gi)), INT(gi + 1), INT(&gi[1]), INT(&gi));
    printf("%d %d %d %d %d\n", INT(gk), INT(gk + 1), INT(&gk[2]), INT(gk[0]), INT(*gk));
    printf("%d %d %d %d\n", SHORT(rows), SHORT(rows[1]), SHORT(rows + 1), SHORT(rows[1][2]));
    printf("%d %d %d %d\n", CHAR(names), CHAR(names[1]), CHAR(names + 1), CHAR(names[1][1]));
    printf("%d %d %d %d %d\n", CHAR(gs), CHAR(gs + 1), CHAR(gs[0]), CHAR(gu), CHAR(gu[1]));
    printf("%d %d %d %d\n", CHAR(texts), CHAR(texts[1]), CHAR(*texts), INT(ptrs));
    printf("%d %d %d %d\n", INT(reader), INT(reader + 1), INT(*reader), INT(&reader));
    printf("%d %d %d %d\n", INT(&*gk), INT(&*reader), CHAR(small), CHAR(*small));
    printf("%d %d %d %d\n", INT(rec->n), SHORT(rec->k), CHAR(rec->s), CHAR(recs[1].text));
    printf("%d %d %d %d\n", CHAR(rec->fixed), INT(rec->limit), INT(&rec->limit), CHAR(rec->s[1]));
    printf("%d %d %d %d %d\n", INT(li), SHORT(lk), CHAR(ls), SHORT(lk[1]), INT(constant));
    printf("%d %d %d\n", INT(&constant), INT(reader++), CHAR(small++));
    printf("%d %d %d %d %d\n", SHORT(*rows), CHAR(*names), CHAR(&*names), CHAR(&**names), INT(--reader));
    printf("%d %d %d %d\n", INT(reader = gk), INT(reader += 1), CHAR(small -= 1), CHAR(rec->text = "x"));
    printf("%d %d %d %d\n", CHAR("abc"), CHAR(("abc")), CHAR(&"abc"[1]), CHAR("abc"[1]));
    printf("%d %d %d %d\n", _Generic(gq, unsigned long long *: 1, default: 0), _Generic(real, double *: 1, default: 0),
           _Generic(recs, struct rec *: 1, const struct rec *: 2, default: 0),
           _Generic(seen, struct rec *: 1, const struct rec *: 2, default: 0));
    printf("%d\n", parameters(li, gk, rows, gs));
    return 0;
}
