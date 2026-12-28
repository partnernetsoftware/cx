/* Functions of libSystem imported by a pragma, with floating types, records by value and seven arguments: called by
 * name, through a pointer and through a pointer in static data.  Run by tools/check-darwin-run.cx. */
typedef struct { double v[2]; } Complex;
typedef struct { long long quot, rem; } Pair;
typedef struct { unsigned bytes; } Address;
#pragma cx import "libSystem" inet_ntoa
#pragma cx import "libSystem" j0
#pragma cx import "libSystem" difftime
#pragma cx import "libSystem" remquof
#pragma cx import "libSystem" cabs
#pragma cx import "libSystem" conj
#pragma cx import "libSystem" lldiv
#pragma cx import "libSystem" getnameinfo
int printf(const char *, ...);
double j0(double);
double difftime(long, long);
float remquof(float, float, int *);
double cabs(Complex);
Complex conj(Complex);
Pair lldiv(long long, long long);
char *inet_ntoa(Address);
int getnameinfo(const void *, unsigned, char *, unsigned, char *, unsigned, int);

static double (*held)(double) = j0;
static double (*held_record)(Complex) = cabs;
static int (*held_seven)(const void *, unsigned, char *, unsigned, char *, unsigned, int) = getnameinfo;

int main(void) {
    Complex c = {{3, -4}}, d = conj(c);
    Complex (*turn)(Complex) = conj;
    float (*rest)(float, float, int *) = remquof;
    int q = 0;
    printf("float %.9g %.9g %.9g\n", j0(0.5), held(0.5), difftime(7, 4));
    printf("single %.9g", (double)remquof(17, 5, &q));
    printf(" %d", q & 7);
    printf(" %.9g\n", (double)rest(-17, 5, &q));
    printf("record %g %g %g %g %g\n", cabs(c), held_record(d), d.v[0], d.v[1], turn(d).v[1]);
    Address a = {0x0403020a};
    printf("only argument %s\n", inet_ntoa(a));
    Pair p = lldiv(-100000000007, 10);
    printf("pair %lld %lld\n", p.quot, p.rem);
#ifdef __APPLE__
    unsigned char address[16] = {16, 2, 0, 80, 127, 0, 0, 1};
    int numeric = 2 | 8;
#else
    unsigned char address[16] = {2, 0, 0, 80, 127, 0, 0, 1};
    int numeric = 1 | 2;
#endif
    char host[64] = "", port[16] = "";
    int r = getnameinfo(address, 16, host, sizeof host, port, sizeof port, numeric);
    printf("seven %d %s %s\n", r, host, port);
    r = held_seven(address, 16, host, sizeof host, port, 0, numeric);
    printf("held %d %s\n", r, host);
    return 0;
}
