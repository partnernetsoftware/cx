static int frame_8k(void) {
    volatile unsigned char bytes[8192];
    bytes[0] = 11;
    bytes[8191] = 13;
    return bytes[0] + bytes[8191];
}

static int frame_64k(void) {
    volatile unsigned char bytes[65536];
    bytes[0] = 17;
    bytes[65535] = 19;
    return bytes[0] + bytes[65535];
}

static int frame_512k(void) {
    volatile unsigned char bytes[524288];
    bytes[0] = 23;
    bytes[524287] = 29;
    return bytes[0] + bytes[524287];
}

int main(void) {
    if (frame_8k() != 24) return 1;
    if (frame_64k() != 36) return 2;
    if (frame_512k() != 52) return 3;
    return 0;
}
