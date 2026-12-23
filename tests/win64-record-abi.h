/* Records of tests/win64-record-abi.c and its host DLL: 1, 2, 4 and 8 bytes travel in a slot by the MS x64
 * convention, the other sizes as the address of a caller-owned copy. */
typedef struct { unsigned char b[1]; } R1;
typedef struct { unsigned char b[2]; } R2;
typedef struct { unsigned char b[3]; } R3;
typedef struct { unsigned char b[4]; } R4;
typedef struct { unsigned char b[5]; } R5;
typedef struct { unsigned char b[7]; } R7;
typedef struct { unsigned char b[8]; } R8;
typedef struct { unsigned char b[12]; } R12;
typedef struct { unsigned char b[16]; } R16;
typedef struct { unsigned char b[24]; } R24;
typedef struct { float v[2]; } F8;
typedef struct { double d; } D8;
#define SIZES(M) M(1) M(2) M(3) M(4) M(5) M(7) M(8) M(12) M(16) M(24)

static int sum(const unsigned char *p, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s = s * 5 % 100003 + p[i];
    return s;
}
static void fill(unsigned char *p, int n, int k) {
    for (int i = 0; i < n; i++) p[i] = (unsigned char)(k * 11 + i * 3 + 1);
}
