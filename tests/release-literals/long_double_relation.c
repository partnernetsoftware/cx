/* Relations of two long double constants: the default arm64 back end folds them in 128 bits. */
int main(void) {
    int bad = 0;
    if (!(1.5L < 2.5L)) bad |= 1;
    if (0.1L > 0.2L) bad |= 2;
    if (!(0x1.8p0L == 1.5L)) bad |= 4;
    if (1e23L != 100000000000000000000000.0L) bad |= 8;
    if (!(0x1p-100L <= 0x1p-99L)) bad |= 16;
    if (0.0L >= 0x0.8p0L) bad |= 32;
    return bad;
}
