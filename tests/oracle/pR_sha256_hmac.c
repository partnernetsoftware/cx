#include <stdio.h>
#include <string.h>

static unsigned rotr32(unsigned x, int n) {
    return (x >> n) | (x << (32 - n));
}

static void sha256_transform(unsigned st[8], const unsigned char blk[64]) {
    static const unsigned k[64] = {
        0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
        0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
        0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
        0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
        0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
        0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
        0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
        0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
    };
    unsigned w[64];
    unsigned a, b, c, d, e, f, g, h, s0, s1, t1, t2, ch, maj;
    int i;
    for (i = 0; i < 16; i++) {
        w[i] = ((unsigned)blk[i * 4] << 24) |
               ((unsigned)blk[i * 4 + 1] << 16) |
               ((unsigned)blk[i * 4 + 2] << 8) |
               (unsigned)blk[i * 4 + 3];
    }
    for (i = 16; i < 64; i++) {
        s0 = rotr32(w[i - 15], 7) ^ rotr32(w[i - 15], 18) ^ (w[i - 15] >> 3);
        s1 = rotr32(w[i - 2], 17) ^ rotr32(w[i - 2], 19) ^ (w[i - 2] >> 10);
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    a = st[0]; b = st[1]; c = st[2]; d = st[3];
    e = st[4]; f = st[5]; g = st[6]; h = st[7];
    for (i = 0; i < 64; i++) {
        s1 = rotr32(e, 6) ^ rotr32(e, 11) ^ rotr32(e, 25);
        ch = (e & f) ^ ((~e) & g);
        t1 = h + s1 + ch + k[i] + w[i];
        s0 = rotr32(a, 2) ^ rotr32(a, 13) ^ rotr32(a, 22);
        maj = (a & b) ^ (a & c) ^ (b & c);
        t2 = s0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    st[0] += a; st[1] += b; st[2] += c; st[3] += d;
    st[4] += e; st[5] += f; st[6] += g; st[7] += h;
}

static void sha256_raw(const unsigned char *msg, int len, unsigned char out[32]) {
    unsigned st[8];
    unsigned char buf[128];
    int i, off, rem;
    unsigned long bits;
    st[0] = 0x6a09e667u; st[1] = 0xbb67ae85u; st[2] = 0x3c6ef372u; st[3] = 0xa54ff53au;
    st[4] = 0x510e527fu; st[5] = 0x9b05688cu; st[6] = 0x1f83d9abu; st[7] = 0x5be0cd19u;
    off = 0;
    while (off + 64 <= len) {
        sha256_transform(st, msg + off);
        off += 64;
    }
    rem = len - off;
    memset(buf, 0, sizeof(buf));
    if (rem > 0) memcpy(buf, msg + off, (size_t)rem);
    buf[rem] = 0x80;
    bits = (unsigned long)len * 8UL;
    if (rem < 56) {
        for (i = 0; i < 8; i++) buf[56 + i] = (unsigned char)((bits >> (56 - i * 8)) & 0xffu);
        sha256_transform(st, buf);
    } else {
        for (i = 0; i < 8; i++) buf[120 + i] = (unsigned char)((bits >> (56 - i * 8)) & 0xffu);
        sha256_transform(st, buf);
        sha256_transform(st, buf + 64);
    }
    for (i = 0; i < 8; i++) {
        out[i * 4]     = (unsigned char)((st[i] >> 24) & 0xffu);
        out[i * 4 + 1] = (unsigned char)((st[i] >> 16) & 0xffu);
        out[i * 4 + 2] = (unsigned char)((st[i] >> 8) & 0xffu);
        out[i * 4 + 3] = (unsigned char)(st[i] & 0xffu);
    }
}

static void hmac_sha256_raw(const unsigned char *key, int klen, const unsigned char *msg, int mlen, unsigned char out[32]) {
    unsigned char kblk[64];
    unsigned char ipad[128];
    unsigned char opad[96];
    unsigned char inner[32];
    int i;
    memset(kblk, 0, 64);
    if (klen > 64) sha256_raw(key, klen, kblk);
    else memcpy(kblk, key, (size_t)klen);
    for (i = 0; i < 64; i++) {
        ipad[i] = (unsigned char)(kblk[i] ^ 0x36);
        opad[i] = (unsigned char)(kblk[i] ^ 0x5c);
    }
    memcpy(ipad + 64, msg, (size_t)mlen);
    sha256_raw(ipad, 64 + mlen, inner);
    memcpy(opad + 64, inner, 32);
    sha256_raw(opad, 96, out);
}

static void print_hex(const char *tag, const unsigned char d[32]) {
    int i;
    printf("%s=", tag);
    for (i = 0; i < 32; i++) printf("%02x", (unsigned)d[i]);
    printf("\n");
}

int main(void) {
    unsigned w[64];
    unsigned char d1[32], d2[32], d3[32];
    printf("sizeof_w=%zu\n", sizeof(w));
    sha256_raw((const unsigned char *)"", 0, d1);
    sha256_raw((const unsigned char *)"abc", 3, d2);
    hmac_sha256_raw((const unsigned char *)"Jefe", 4,
                    (const unsigned char *)"what do ya want for nothing?", 28, d3);
    print_hex("sha256_empty", d1);
    print_hex("sha256_abc", d2);
    print_hex("rfc4231_c2", d3);
    return 0;
}
