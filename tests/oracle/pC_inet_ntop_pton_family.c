/* inet_ntop/inet_pton for AF_INET and AF_INET6 (RFC 5952 text, :: compression, embedded IPv4,
 * buffer limits, unknown family) against the reference libc; values are the target AF_* constants. */
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
static const char *v6hex[] = {
  "00000000000000000000000000000000", "00000000000000000000000000000001",
  "20010db8000000000000000000000001", "20010db8000000010000000000000001",
  "00000000000000000000ffffc0000201", "00000000000000000000000001020304",
  "fe800000000000000211 22fffe334455", "20010000000000010000000000000000",
  "20010db8000100000001000000000001", "ffffffffffffffffffffffffffffffff",
  "00010000000000000000000000000000", "00000000000000000000fffe01020304",
  "00000000000000000000000000000002", "20010db8000000000001000000000000"
};
static const char *texts[] = {
  "::", "::1", "1::", "2001:DB8::1", "::ffff:192.0.2.1", "1:2:3:4:5:6:7:8", "1:2:3:4:5:6:1.2.3.4",
  "fe80::211:22ff:fe33:4455", ":", ":::", "1:", ":1", "1::2::3", "12345::", "1:2:3:4:5:6:7:8:9",
  "1:2:3:4:5:6:7::", "::1.2.3", "::1.2.3.256", "1:2:3:4:5:6:7:1.2.3.4", "g::", "", "::ffff:1.2.3.4:5",
  ":::1", "1:::2", "::1:::", "::ffff:192.000.2.1", "::ffff:192.0.2.01", "::0.0.0.0", "1::2:3:4:5:6:7"
};
static int hx(int c) { return c <= '9' ? c - '0' : c - 'a' + 10; }
int main(void) {
  char buf[64];
  unsigned char a[16];
  for (unsigned i = 0; i < sizeof v6hex / sizeof v6hex[0]; i++) {
    const char *h = v6hex[i];
    int k = 0;
    for (int j = 0; j < 16; j++) {
      while (h[k] == ' ') k++;
      a[j] = (unsigned char)(hx(h[k]) * 16 + hx(h[k + 1]));
      k += 2;
    }
    const char *r = inet_ntop(AF_INET6, a, buf, sizeof buf);
    unsigned char back[16];
    printf("ntop6[%u] %s roundtrip=%d\n", i, r ? r : "(null)",
           r && inet_pton(AF_INET6, buf, back) == 1 ? !memcmp(back, a, 16) : -1);
  }
  for (unsigned i = 0; i < sizeof texts / sizeof texts[0]; i++) {
    unsigned char o[16];
    memset(o, 0xaa, sizeof o);
    int rc = inet_pton(AF_INET6, texts[i], o);
    printf("pton6 '%s' rc=%d", texts[i], rc);
    if (rc == 1) { inet_ntop(AF_INET6, o, buf, sizeof buf); printf(" -> %s", buf); }
    printf("\n");
  }
  unsigned char v4[4] = {10, 200, 3, 255};
  printf("v4 %s\n", inet_ntop(AF_INET, v4, buf, sizeof buf));
  printf("v4-small %s v4-exact %s\n", inet_ntop(AF_INET, v4, buf, 12) ? "ok" : "null", inet_ntop(AF_INET, v4, buf, 13) ? "ok" : "null");
  unsigned char m[16] = {0,0,0,0,0,0,0,0,0,0,0xff,0xff,192,0,2,1};
  printf("v6-small %s v6-exact %s\n", inet_ntop(AF_INET6, m, buf, 16) ? "ok" : "null", inet_ntop(AF_INET6, m, buf, 17) ? "ok" : "null");
  printf("bad-af ntop=%s pton=%d\n", inet_ntop(12345, v4, buf, sizeof buf) ? "ok" : "null", inet_pton(12345, "1.2.3.4", a));
  printf("pton4 %d %d %d\n", inet_pton(AF_INET, "1.2.3.4", a), inet_pton(AF_INET, "1.2.3", a), inet_pton(AF_INET, "::1", a));
  printf("pton4-zeros %d %d %d %d\n", inet_pton(AF_INET, "0.0.0.0", a), inet_pton(AF_INET, "01.2.3.4", a),
         inet_pton(AF_INET, "1.2.3.04", a), inet_pton(AF_INET, "192.000.2.1", a));
  return 0;
}
