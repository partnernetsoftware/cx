/* Windows process buffers use 16-bit code units, independent of host wchar_t. */
typedef unsigned short U16;
static unsigned short cmdline[16384];
struct Scratch { unsigned short cwdw[2048]; unsigned short guard; };

static void put_unit(U16 *out, int index, unsigned int value) {
    out[index] = (U16)value;
}

int main(void) {
    struct Scratch scratch;
    unsigned short local[4];
    if (sizeof(cmdline) != 32768 || sizeof(scratch.cwdw) != 4096 ||
        sizeof(local) != 8 || sizeof(U16) != 2) return 11;
    scratch.guard = 0x1234;
    put_unit(scratch.cwdw, 0, 0x41);
    put_unit(scratch.cwdw, 1, 0x4e2d);
    put_unit(scratch.cwdw, 2, 0xd83d);
    put_unit(scratch.cwdw, 3, 0xde00);
    put_unit(scratch.cwdw, 4, 0);
    put_unit(scratch.cwdw, 2047, 0xffff);
    if (scratch.guard != 0x1234 || scratch.cwdw[2047] != 0xffff) return 12;
    for (int i = 0; i < 5; i++) put_unit(cmdline, i, scratch.cwdw[i]);
    const unsigned char *raw = (const unsigned char *)cmdline;
    if (raw[0] != 0x41 || raw[1] != 0 || raw[2] != 0x2d || raw[3] != 0x4e ||
        raw[4] != 0x3d || raw[5] != 0xd8 || raw[6] != 0x00 || raw[7] != 0xde ||
        raw[8] != 0 || raw[9] != 0) return 13;
    put_unit(local, 3, 0x10041);
    if (local[3] != 0x41) return 14;
    int index = 3;
    if (local[index] != 0x41) return 15;
    return 0;
}
